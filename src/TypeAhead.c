/*
 * TypeAhead - type the first letters of a file or drawer name to jump to it
 * in Workbench 3.1 drawer windows and in ASL file requesters.
 * TypeAhead by TjLaZer 2026
 */
#include "amiga.h"

APTR execBase, dosBase, keymapBase, intuitionBase, wbBase, aslBase, iconBase, timerBase;

static const char vers[] __attribute__((used)) = "$VER: TypeAhead 1.4 (12.12.2026) by TjLaZer 2026";

static ULONG TIMEOUT_MICROS=1000000UL;   /* pause that starts a new search (TIMEOUT, tenths) */
#define MAXPREFIX 30

/* ---------------- shared state between handler and main task ---------------- */
struct KeyEv { UWORD code, qual; ULONG secs, micro; APTR prevaddr; APTR window; UBYTE target; };
#define TGT_WB  1
#define TGT_ASL 2
#define RING 32
static volatile struct KeyEv ring[RING];
static volatile UWORD rhead, rtail;
static APTR mainTask;
static ULONG keySig;
static UBYTE swallowUp[16];       /* bitmap of raw keys whose up-event we eat */

/* ---------------- Workbench internals (located at runtime) ---------------- */
static APTR wbSelectOne, wbDeselectAll, wbMenuUpdate, wbScrollFn;
static ULONG wbPosSize;
static int wbOK;

#define WB_DD        0x48    /* WBObject -> drawer data */
#define WB_DD_WIN    0x1aa   /* drawer data -> Window */
#define WB_DD_KIDS   0x1b2   /* drawer data -> MinList of children */
#define WB_OBJ_NAME  0x8c    /* WBObject -> name */
#define WB_MASTER    0xf4    /* wbbase -> master object list head */
#define WB_PORT      0x30    /* wbbase -> request MsgPort */
#define WB_FLAGS     0x2d    /* wbbase byte: bit1 running, bit3 quitting */

static int debug;
static char lg[4096]; static int lgn;
static void logs(const char *t){ if(!debug) return;
  while(*t){ if(lgn>=4090){ int i; for(i=0;i<2048;i++) lg[i]=lg[i+2042]; lgn=2048; }   /* keep the newest part */
    lg[lgn++]=*t++; } }
static void logx(ULONG v){ char b[10]; int i; if(!debug) return; for(i=7;i>=0;i--){ int n=v&15; b[i]=n<10?'0'+n:'a'+n-10; v>>=4;} b[8]=' '; b[9]=0; logs(b); }
static void logd(ULONG v){   /* decimal without division (68000-safe, no libgcc) */
  static const ULONG pw[]={1000000000UL,100000000UL,10000000UL,1000000UL,100000UL,10000UL,1000UL,100UL,10UL,1UL};
  char b[12]; int i, n=0, started=0; if(!debug) return;
  for(i=0;i<10;i++){ char d='0'; while(v>=pw[i]){ v-=pw[i]; d++; } if(d!='0'||started||i==9){ b[n++]=d; started=1; } }
  b[n]=0; logs(b); }
static ULONG ms(ULONG us){ ULONG r=0; while(us>=1000000UL){ us-=1000000UL; r+=1000; } while(us>=1000){ us-=1000; r++; } return r; }
static void logflush(void){ APTR f; if(!debug||!lgn) return; f=Open("RAM:TypeAhead.log",1006); if(f){ Write(f,lg,lgn); Close(f);} }

static LONG callwb1(APTR fn, APTR arg){
  register LONG r __asm__("d0") = 0;
  register APTR f __asm__("a0") = fn;
  register APTR a __asm__("a1") = arg;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tmove.l %%a1,-(%%sp)\n\tjsr (%%a0)\n\taddq.l #4,%%sp\n\tmove.l (%%sp)+,%%a6"
    : "+r"(r), "+r"(f), "+r"(a) : "r"(wbBase) : "d1","cc","memory");
  return r;
}
static LONG callwb0(APTR fn){
  register LONG r __asm__("d0") = 0;
  register APTR f __asm__("a0") = fn;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr (%%a0)\n\tmove.l (%%sp)+,%%a6"
    : "+r"(r), "+r"(f) : "r"(wbBase) : "d1","a1","cc","memory");
  return r;
}

static UWORD rw(const UBYTE *p){ return (p[0]<<8)|p[1]; }
static APTR pcrel(const UBYTE *p){ /* p points at 4eba/487a opcode */ return (APTR)(p+2+(WORD)rw(p+2)); }

static int findWB(void){
  /* locate the ROM-resident workbench.library code via its library vectors */
  static const UBYTE sig[]={0x48,0xe7,0x00,0x30,0x26,0x6f,0x00,0x0c,0x24,0x6f,0x00,0x10,0x70,0x03,0xc0,0x6b,0x00,0x1a,0x67,0x04,0x70,0x01,0x60,0x02,0x70,0x00,0x4a,0x80,0x66,0x04,0x4e,0xba};
  const UBYTE *lo, *hi, *p;
  APTR rt;
  if(*(UWORD*)((UBYTE*)wbBase+20) != 40) { logs("wb not v40\n"); return 0; }
  wbPosSize=*(UWORD*)((UBYTE*)wbBase+18);
  rt=FindResident("workbench.library");
  if(!rt) { logs("no resident\n"); return 0; }
  lo=(const UBYTE*)rt; hi=*(const UBYTE**)((UBYTE*)rt+6) - 0x40;   /* rt_EndSkip */
  for(p=lo;p<hi;p+=2){
    int i; for(i=0;i<(int)sizeof sig;i++) if(p[i]!=sig[i]) break;
    if(i==(int)sizeof sig){
      /* validate offsets used below: movea.l $48(a2),a3 ; tst.l $1aa(a3) ; pea x(pc) ; move.l $1ba(a3),-(sp) */
      if(rw(p+0x22)!=0x266a||rw(p+0x24)!=WB_DD) break;
      if(rw(p+0x2a)!=0x4aab||rw(p+0x2c)!=WB_DD_WIN) break;
      if(rw(p+0x30)!=0x487a||rw(p+0x34)!=0x2f2b||rw(p+0x36)!=WB_DD_KIDS+8) break;
      wbDeselectAll=pcrel(p+0x1e);
      wbSelectOne=pcrel(p+0x30);
      { const UBYTE *d=wbDeselectAll;
        if(rw(d)!=0x4e55||rw(d+0x22)!=0x4eba) break;
        wbMenuUpdate=pcrel(d+0x22); }
      { const UBYTE *q; static const UBYTE rs[]={0x27,0x44,0x00,0x30,0x27,0x47,0x00,0x34,0x2f,0x2f,0x00,0x28,0x4e,0xba};
        wbScrollFn=NULL;
        for(q=lo;q<hi;q+=2){ int j; for(j=0;j<(int)sizeof rs;j++) if(q[j]!=rs[j]) break;
          if(j==(int)sizeof rs){ const UBYTE *t=pcrel(q+12); if(rw(t)==0x4e55&&rw(t+12)==0x246b&&rw(t+14)==WB_DD) wbScrollFn=(APTR)t; break; } } }
      logs("wb found "); logx((ULONG)p); logx((ULONG)wbSelectOne); logx((ULONG)wbDeselectAll); logx((ULONG)wbMenuUpdate); logx((ULONG)wbScrollFn); logs("\n");
      return 1;
    }
  }
  logs("wb sig not found\n");
  return 0;
}

static int isWBWindow(APTR win){
  ULONG port;
  if(!wbOK||!win) return 0;
  port=*(ULONG*)((UBYTE*)win+0x56);           /* Window->UserPort */
  if(port<(ULONG)wbBase || port>=(ULONG)wbBase+wbPosSize) return 0;
  /* drawer windows and the main Workbench window only carry system/scroller gadgets;
     Workbench's own requesters (Rename, Execute Command, Information...) share its
     port but contain a text field, and typing there must go to the field */
  { UBYTE *g=*(UBYTE**)((UBYTE*)win+0x3e); int n=0;
    for(; g && n<64; g=*(UBYTE**)g, n++) if((*(UWORD*)(g+0x10)&7)==4) return 0; }
  return 1;
}

/* ---------------- OS 3.5/3.9 Workbench ----------------
   workbench.library 44+ has its own type-to-select. Its pause is the
   "type restart time" (whole seconds, default 3), which can be set with
   WorkbenchControlA(): we set it from TIMEOUT and put the old value back on quit. */
#define WBCTRLA_GetTypeRestartTime 0x8000a02f
#define WBCTRLA_SetTypeRestartTime 0x8000a030
static ULONG oldRestart; static int restartSet;
static void setRestartTime(void){
  static ULONG tags[4]; ULONG secs;
  if(!wbBase || *(UWORD*)((UBYTE*)wbBase+20)<44) return;
  tags[0]=WBCTRLA_GetTypeRestartTime; tags[1]=(ULONG)&oldRestart; tags[2]=0;
  if(!WorkbenchControlA(NULL,tags)) { logs("wb44+: no restart time control\n"); return; }
  secs=0; { ULONG ms_=TIMEOUT_MICROS; while(ms_>=1000000UL){ ms_-=1000000UL; secs++; } if(ms_>=500000UL) secs++; }
  if(secs<1) secs=1;
  tags[0]=WBCTRLA_SetTypeRestartTime; tags[1]=secs; tags[2]=0;
  if(WorkbenchControlA(NULL,tags)){ restartSet=1; logs("wb44+: type restart time "); logd(oldRestart); logs(" -> "); logd(secs); logs(" s\n"); }
}
static void restoreRestartTime(void){
  static ULONG tags[4];
  if(!restartSet) return;
  tags[0]=WBCTRLA_SetTypeRestartTime; tags[1]=oldRestart; tags[2]=0;
  WorkbenchControlA(NULL,tags); restartSet=0;
}

/* ---------------- matching ---------------- */
static UBYTE up(UBYTE c){ if((c>='a'&&c<='z')||(c>=0xe0&&c<=0xfe&&c!=0xf7)) c-=32; return c; }
static int prefixeq(const char *name, const char *pre){
  while(*pre){ if(up((UBYTE)*name)!=up((UBYTE)*pre)) return 0; name++; pre++; } return 1; }
static int cmpname(const char *a, const char *b){
  for(;;){ UBYTE x=up((UBYTE)*a), y=up((UBYTE)*b); if(x!=y) return x<y?-1:1; if(!x) return 0; a++; b++; } }

/* ---------------- code run inside the Workbench process ---------------- */
struct WBCall {
  UWORD type;               /* 6 = call function */
  struct Message msg;       /* Workbench passes &msg */
  void (*func)(struct Message *);
  APTR window;
  char prefix[MAXPREFIX+2];
  LONG result;
};
static struct WBCall wbcall;

static APTR nodeobj(struct Node *n){ return (UBYTE*)n - n->ln_Type; }

static void ensureVisible(APTR dobj, APTR dd, APTR obj, APTR win);
static void wbfunc(struct Message *m){
  struct WBCall *c=(struct WBCall*)((UBYTE*)m-2);
  struct Node *n; APTR obj, dd=NULL, best=NULL, dobj=NULL;
  c->result=0;
  /* find the drawer whose window this is */
  for(n=*(struct Node**)((UBYTE*)wbBase+WB_MASTER); n && n->ln_Succ; n=n->ln_Succ){
    obj=nodeobj(n);
    { APTR d=*(APTR*)((UBYTE*)obj+WB_DD);
      if(d && *(APTR*)((UBYTE*)d+WB_DD_WIN)==c->window){ dd=d; dobj=obj; break; } }
  }
  if(dd){
    struct Node *k;
    for(k=*(struct Node**)((UBYTE*)dd+WB_DD_KIDS); k && k->ln_Succ; k=k->ln_Succ){
      APTR o=nodeobj(k); const char *nm=*(const char**)((UBYTE*)o+WB_OBJ_NAME);
      if(nm && prefixeq(nm,c->prefix)){
        if(!best || cmpname(nm,*(const char**)((UBYTE*)best+WB_OBJ_NAME))<0) best=o;
      }
    }
    if(best){
      callwb0(wbDeselectAll);
      callwb1(wbSelectOne,best);
      callwb0(wbMenuUpdate);
      ensureVisible(dobj,dd,best,c->window);
      c->result=1;
    }
    c->result|= dd?2:0;
  }
  ReplyMsg(m);
}

static LONG rl(APTR p, int o){ return *(LONG*)((UBYTE*)p+o); }
static WORD rwd(APTR p, int o){ return *(WORD*)((UBYTE*)p+o); }
static void ensureVisible(APTR dobj, APTR dd, APTR obj, APTR win){
  LONG cx=rl(dd,0x30), cy=rl(dd,0x34), nx=cx, ny=cy;
  LONG vw=rwd(win,8)-*((BYTE*)win+0x36)-*((BYTE*)win+0x38);
  LONG vh=rwd(win,10)-*((BYTE*)win+0x37)-*((BYTE*)win+0x39);
  LONG ox=rl(obj,0x4c), oy=rl(obj,0x50), ow=rwd(obj,0xcc), oh=rwd(obj,0xce)+12;

  if(!wbScrollFn) return;
  if(rwd(dd,0x3c)>1){                       /* text view: rows only */
    oh=rwd(obj,0xce)+1;
    if(oy<cy) ny=oy; else if(oy+oh>cy+vh) ny=oy+oh-vh;
  } else {
    const char *nm=*(const char**)((UBYTE*)obj+WB_OBJ_NAME);
    LONG lw=0; while(nm&&nm[lw]) lw++; lw*=8;      /* label width (topaz 8 estimate) */
    if(lw>ow){ ox-= (lw-ow)/2; ow=lw; }
    if(ox<cx) nx=ox-4; else if(ox+ow>cx+vw) nx=ox+ow-vw+4;
    if(oy<cy) ny=oy-4; else if(oy+oh>cy+vh) ny=oy+oh-vh+4;
  }
  if(nx!=cx||ny!=cy){ *(LONG*)((UBYTE*)dd+0x30)=nx; *(LONG*)((UBYTE*)dd+0x34)=ny; callwb1(wbScrollFn,dobj); }
}
static APTR replyPort;
static void sendWB(APTR win, const char *pre){
  int i; UBYTE f=*((UBYTE*)wbBase+WB_FLAGS);
  if(!(f&2) || (f&8)) return;
  wbcall.type=6;
  wbcall.msg.mn_Node.ln_Type=NT_MESSAGE;
  wbcall.msg.mn_ReplyPort=replyPort;
  wbcall.msg.mn_Length=sizeof(wbcall)-2;
  wbcall.func=wbfunc;
  wbcall.window=win;
  for(i=0;pre[i]&&i<MAXPREFIX;i++) wbcall.prefix[i]=pre[i];
  wbcall.prefix[i]=0;
  { struct timeval a,b; a.tv_secs=a.tv_micro=b.tv_secs=b.tv_micro=0;
    if(debug&&timerBase) GetSysTime(&a);
    PutMsg((UBYTE*)wbBase+WB_PORT,&wbcall.msg);
    WaitPort(replyPort); GetMsg(replyPort);
    if(debug&&timerBase) GetSysTime(&b);
    logs("search \""); logs(pre); logs(wbcall.result&1?"\" found":"\" no match"); logs(", Workbench took ");
    logd(ms((b.tv_secs-a.tv_secs)*1000000UL+b.tv_micro-a.tv_micro)); logs("ms\n"); }
}

/* ---------------- input handler (runs in input.device task) ---------------- */
static int printable(UWORD code){
  return code<=0x0d || (code>=0x10&&code<=0x1b) || (code>=0x20&&code<=0x2b) || (code>=0x30&&code<=0x3a)
      || code==0x40 || code==0x41 || code==0x45;
}
struct InputEvent *handler_c(struct InputEvent *list){
  struct InputEvent *ie;
  for(ie=list; ie; ie=ie->ie_NextEvent){
    if(ie->ie_Class!=IECLASS_RAWKEY) continue;
    { UWORD code=ie->ie_Code&0x7f; int upk=ie->ie_Code&0x80;
      if(code>=0x80) continue;
      if(upk){ if(swallowUp[code>>3]&(1<<(code&7))){ swallowUp[code>>3]&=~(1<<(code&7)); ie->ie_Class=0; } continue; }
      if(ie->ie_Qualifier&(IEQUALIFIER_CONTROL|IEQUALIFIER_LALT|IEQUALIFIER_RALT|IEQUALIFIER_LCOMMAND|IEQUALIFIER_RCOMMAND)) continue;
      if(!printable(code)) continue;
      { APTR win=*(APTR*)((UBYTE*)intuitionBase+0x34);   /* ActiveWindow */
        UBYTE tgt=0;
        if(isWBWindow(win)) tgt=TGT_WB;
        if(!tgt) continue;
        { UWORD nh=(rhead+1)%RING;
          if(nh!=rtail && !(ie->ie_Qualifier&IEQUALIFIER_REPEAT)){
            volatile struct KeyEv *k=&ring[rhead];
            k->code=code; k->qual=ie->ie_Qualifier; { struct timeval tv;            /* our own clock: some input drivers stamp keys oddly */
              if(timerBase) GetSysTime(&tv); else tv=ie->ie_TimeStamp;
              k->secs=tv.tv_secs; k->micro=tv.tv_micro; }
            k->prevaddr=ie->ie_position.ie_addr; k->window=win; k->target=tgt;
            rhead=nh;
            Signal(mainTask,keySig);
          }
        }
        swallowUp[code>>3]|=1<<(code&7);
        ie->ie_Class=0;   /* IECLASS_NULL: eat it */
      }
    }
  }
  return list;
}
extern void handler_entry(void);
__asm__(".text\n\t.globl handler_entry\nhandler_entry:\n\t"
        "movem.l %d2-%d7/%a2-%a6,-(%sp)\n\t"
        "move.l %a0,-(%sp)\n\t"
        "jsr handler_c\n\t"
        "addq.l #4,%sp\n\t"
        "movem.l (%sp)+,%d2-%d7/%a2-%a6\n\t"
        "rts\n");


/* ======================= ASL file requester support ======================= */
/* asl.library 45.x (OS 3.9) keeps the File field active, so type-ahead there is an
   autocomplete: after asl's own edit hook runs we fill in the rest of the first
   matching list entry and leave the cursor after the typed letters.  The hook is
   called by Intuition from the input.device task, so it only touches the edit buffer. */
static UBYTE *aslEdit;           /* asl's string edit hook entry (patched) */
static UBYTE aslEditSaved[8];
APTR aslEditCont;                /* aslEdit+8 */
volatile LONG aslUse;
static char lastComp[260]; static WORD lastPos=-1; static APTR lastGad;
static int streq(const char *a, const char *b){ while(*a&&*a==*b){a++;b++;} return *a==*b; }

#define AR_GADTAB  0xa0          /* req -> gadget table */
#define AR_FILEGAD 0x1be         /* gadget table -> File string gadget */
static UWORD arList;             /* req -> MinList of entries: $56c (v45), $460 (v40) */
static UWORD aslVer;

void asl_edit_post(APTR hook, ULONG *msg, UBYTE *sgw){
  APTR gad, req; char *wb; WORD pos, op, maxc; int ours;
  if(!msg || *msg!=1) return;                         /* SGH_KEY only */
  gad=*(APTR*)sgw; req=*(APTR*)((UBYTE*)hook+16);    /* h_Data = requester */
  if(!gad||!req) return;
  if(aslVer==45){ APTR gt=*(APTR*)((UBYTE*)req+AR_GADTAB); if(!gt || *(APTR*)((UBYTE*)gt+AR_FILEGAD)!=gad) return; }
  /* v40 only puts this hook on the File field */
  op=*(UWORD*)(sgw+0x2a); wb=*(char**)(sgw+8); pos=*(WORD*)(sgw+0x1a);
  maxc=*(WORD*)(*(UBYTE**)(sgw+4)+10);
  ours = (gad==lastGad && lastPos>=0 && streq(*(char**)(sgw+12),lastComp));
  if(op==8 /*EO_INSERTCHAR*/ || op==7 /*EO_REPLACECHAR*/){
    struct Node *n, *hn=NULL; const char *hit=NULL; char save; WORD nc=*(WORD*)(sgw+0x1c);
    int restart = (!ours && pos==1 && nc>1);           /* first letter typed at start of a pre-filled field */
    if(!ours && pos!=nc && !restart) { lastPos=-1; return; }   /* editing in the middle: leave alone */
    save=wb[pos]; wb[pos]=0;                          /* typed part only */
    for(n=*(struct Node**)((UBYTE*)req+arList); n && n->ln_Succ; n=n->ln_Succ)
      if(n->ln_Name && pos && prefixeq(n->ln_Name,wb) && (!hit || cmpname(n->ln_Name,hit)<0)){ hit=n->ln_Name; hn=n; }   /* alphabetically first match */
    if(hit){
      int l=0; while(hit[l] && l<maxc-1){ wb[l]=hit[l]; l++; }
      /* v40 accepts a drawer name in the File field as a file; with a "/" Return opens the drawer */
      if(aslVer==40 && (hn->ln_Type&0xbf)==2 && l<maxc-1) wb[l++]='/';
      wb[l]=0;
      *(WORD*)(sgw+0x1c)=l;
      { int k; for(k=0;k<=l;k++) lastComp[k]=wb[k]; }
      lastPos=pos; lastGad=gad;
    } else if(restart){
      wb[pos]=save; lastPos=-1; return;               /* no match: keep asl's normal insert */
    } else {
      *(WORD*)(sgw+0x1c)=pos; lastPos=-1;             /* drop the old completion */
    }
    *(ULONG*)(sgw+0x1e)|=0x10;                         /* SGA_REDISPLAY */
  } else if(op==2 /*EO_DELBACKWARD*/ && ours){
    wb[pos]=0; *(WORD*)(sgw+0x1c)=pos; lastPos=-1;    /* Backspace removes the completion too */
    *(ULONG*)(sgw+0x1e)|=0x10;
  } else if(op!=1) lastPos=-1;
}
extern void asl_edit_wrap(void), asl_edit_tramp(void);
__asm__(".text\n\t.globl asl_edit_wrap\nasl_edit_wrap:\n\t"
  "addq.l #1,aslUse\n\t"
  "movem.l %a0-%a2,-(%sp)\n\t"
  "jsr asl_edit_tramp\n\t"
  "movem.l (%sp)+,%a0-%a2\n\t"
  "movem.l %d0-%d1/%a0-%a1,-(%sp)\n\t"
  "move.l %a2,-(%sp)\n\t"
  "move.l %a1,-(%sp)\n\t"
  "move.l %a0,-(%sp)\n\t"
  "jsr asl_edit_post\n\t"
  "lea 12(%sp),%sp\n\t"
  "movem.l (%sp)+,%d0-%d1/%a0-%a1\n\t"
  "subq.l #1,aslUse\n\t"
  "rts\n"
  "\t.globl asl_edit_tramp\n\t.even\nasl_edit_tramp:\n\t"
  "jmp aslTramp\n");
UWORD aslTramp[7];               /* 8 displaced bytes of asl's hook + jmp back */

static int memeq(const UBYTE *a, const UBYTE *b, int n){ while(n--) if(*a++!=*b++) return 0; return 1; }
static int patchASL(void){
  /* start of asl's File field edit hook.
     v45: suba.w #12,sp; movem.l a3/a6,-(sp); move.l a1,16(sp); moveq #1,d0; cmp.l (a1),d0; beq; moveq #0,d0; bra.w; movea.l 16(a0),a0
     v40: link a5,#-8; movem.l a2-a4/a6,-(sp); exg a2,a1; movea.l a0,a3; move.l a1,-4(a5); movea.l 16(a3),a3; movea.w #4,a0; ... */
  static const UBYTE es45[]={0x9e,0xfc,0x00,0x0c,0x48,0xe7,0x00,0x12,0x2f,0x49,0x00,0x10,0x70,0x01,0xb0,0x91,0x67,0x06,0x70,0x00,0x60,0x00,0x00,0xbe,0x20,0x68,0x00,0x10};
  static const UBYTE es40[]={0x4e,0x55,0xff,0xf8,0x48,0xe7,0x00,0x3a,0xc5,0x49,0x26,0x48,0x2b,0x49,0xff,0xfc,0x26,0x6b,0x00,0x10,0x30,0x7c,0x00,0x04,0x22,0x50,0x2f,0x49,0x00,0x10,0x70,0x01,0xb0,0x92,0x67,0x06};
  const UBYTE *p, *lo, *hi, *es; int i, esl; ULONG size;
  if(!aslBase) return 0;
  aslVer=*(UWORD*)((UBYTE*)aslBase+20);
  if(aslVer==45){ es=es45; esl=sizeof es45; arList=0x56c; }
  else if(aslVer==40){ es=es40; esl=sizeof es40; arList=0x460; }
  else { logs("asl version not supported\n"); return 0; }
  /* code hunk: walk back from the AslRequest() vector to the RomTag */
  if(*(UWORD*)((UBYTE*)aslBase-60)!=0x4ef9) return 0;
  lo=*(const UBYTE**)((UBYTE*)aslBase-58);
  for(i=0;i<0x10000;i+=2){ p=lo-i; if(rw(p)==0x4afc && *(const UBYTE**)(p+2)==p) break; }
  if(i>=0x10000){ logs("asl romtag?\n"); return 0; }
  lo=p;
  size=*(const ULONG*)(p-12);               /* LoadSeg hunk: [size][next][data] , RomTag at data+4 */
  if(size<0x1000||size>0x40000) size=0x10000;
  hi=p-4+size-8-sizeof es45;
  aslEdit=NULL;
  for(p=lo;p<hi;p+=2) if(p[0]==es[0] && memeq(p,es,esl)){ aslEdit=(UBYTE*)p; break; }
  if(!aslEdit){ logs("asl sig not found\n"); return 0; }
  logs("asl edit "); logx(aslVer); logx((ULONG)aslEdit); logs("\n");
  Forbid();
  for(i=0;i<8;i++) aslEditSaved[i]=aslEdit[i];
  { UBYTE *t=(UBYTE*)aslTramp; for(i=0;i<8;i++) t[i]=aslEdit[i];
    t[8]=0x4e; t[9]=0xf9; *(APTR*)(t+10)=aslEdit+8; }               /* jmp back after the displaced code */
  aslEditCont=aslEdit+8;
  aslEdit[0]=0x4e; aslEdit[1]=0xf9; *(APTR*)(aslEdit+2)=(APTR)asl_edit_wrap;   /* jmp asl_edit_wrap */
  aslEdit[6]=0x4e; aslEdit[7]=0x71;                                            /* nop */
  CacheClearU();
  Permit();
  return 1;
}
static void unpatchASL(void){
  int i;
  if(!aslEdit) return;
  Forbid();
  for(i=0;i<8;i++) aslEdit[i]=aslEditSaved[i];
  CacheClearU();
  Permit();
  while(aslUse) Delay(5);
  aslEdit=NULL;
}


static LONG parseNum(const char *s){ LONG v=0; if(!s) return -1; while(*s==' ')s++; if(*s<'0'||*s>'9') return -1; while(*s>='0'&&*s<='9') v=v*10+(*s++-'0'); return v; }
static void setTimeout(LONG tenths){ if(tenths>=2 && tenths<=100) TIMEOUT_MICROS=(ULONG)tenths*100000UL; }
static void readOptions(APTR wbmsg){
  if(wbmsg){                                  /* Workbench: icon Tool Types */
    struct { BYTE pad[36]; ULONG *args; } *sm=wbmsg;
    APTR lock=(APTR)sm->args[0], old; const char *name=(const char*)sm->args[1]; APTR dobj;
    iconBase=OpenLibrary("icon.library",37);
    if(!iconBase) return;
    old=CurrentDir(lock);
    dobj=GetDiskObject(name);
    if(dobj){ APTR tt=*(APTR*)((UBYTE*)dobj+54);
      if(tt){ setTimeout(parseNum(FindToolType(tt,"TIMEOUT"))); if(FindToolType(tt,"DEBUG")) debug=1; }
      FreeDiskObject(dobj); }
    CurrentDir(old);
    CloseLibrary(iconBase); iconBase=NULL;
  } else {                                    /* Shell: TIMEOUT/K/N, DEBUG/S */
    LONG arr[2]={0,0}; APTR rd=ReadArgs("TIMEOUT/K/N,DEBUG/S",arr,NULL);
    if(rd){ if(arr[0]) setTimeout(*(LONG*)arr[0]); if(arr[1]) debug=1; FreeArgs(rd); }
  }
}

/* ---------------- main ---------------- */
static char prefix[MAXPREFIX+2];
static APTR timerPort, timerReq;
static int plen;
static ULONG lastS, lastM;
static APTR lastWin;

int main(void){
  struct Process { UBYTE pad[0x5c]; struct MsgPort pr_MsgPort; } *me;
  APTR wbmsg=NULL, inport=NULL, ioreq=NULL, oldport;
  struct Interrupt hi;
  struct MsgPort *myport=NULL;
  int devopen=0;

  me=FindTask(NULL);
  if(*(ULONG*)((UBYTE*)me+0xac)==0){ WaitPort(&me->pr_MsgPort); wbmsg=GetMsg(&me->pr_MsgPort); }
  dosBase=OpenLibrary("dos.library",37);
  intuitionBase=OpenLibrary("intuition.library",37);
  keymapBase=OpenLibrary("keymap.library",37);
  if(!dosBase||!intuitionBase||!keymapBase) goto out;

  Forbid();
  oldport=FindPort("TypeAhead.rendezvous");
  if(oldport){ Signal(((struct MsgPort*)oldport)->mp_SigTask,SIGBREAKF_CTRL_C); Permit(); goto out; }
  Permit();
  readOptions(wbmsg);

  wbBase=OpenLibrary("workbench.library",39);
  if(wbBase){ wbOK=findWB(); if(!wbOK) setRestartTime(); }
  aslBase=OpenLibrary("asl.library",38);
  patchASL();

  timerPort=CreateMsgPort();
  if(timerPort){ timerReq=CreateIORequest(timerPort,40);
    if(timerReq && !OpenDevice("timer.device",1,timerReq,0)) timerBase=*(APTR*)((UBYTE*)timerReq+20); }
  myport=CreateMsgPort(); replyPort=CreateMsgPort();
  if(!myport||!replyPort) goto out;
  myport->mp_Node.ln_Name="TypeAhead.rendezvous"; myport->mp_Node.ln_Pri=-128;
  AddPort(myport);

  mainTask=me; keySig=1UL<<AllocSignal(-1);
  inport=CreateMsgPort(); ioreq=CreateIORequest(inport,sizeof(struct IOStdReq));
  if(!ioreq||OpenDevice("input.device",0,ioreq,0)) goto out;
  devopen=1;
  { char *p=(char*)&hi; unsigned i; for(i=0;i<sizeof hi;i++) p[i]=0; }
  hi.is_Node.ln_Type=NT_INTERRUPT; hi.is_Node.ln_Pri=60; hi.is_Node.ln_Name="TypeAhead";
  hi.is_Code=handler_entry;
  ((struct IOStdReq*)ioreq)->io_Command=IND_ADDHANDLER; ((struct IOStdReq*)ioreq)->io_Data=&hi;
  DoIO(ioreq);
  logs("running, TIMEOUT "); logd(ms(TIMEOUT_MICROS)); logs(" ms, timer "); logs(timerBase?"ok\n":"missing\n"); logflush();

  for(;;){
    ULONG s=Wait(keySig|SIGBREAKF_CTRL_C);
    if(s&SIGBREAKF_CTRL_C) break;
    for(;;){ int dirty=0; APTR dwin=NULL;
    while(rtail!=rhead){
      struct KeyEv k; char buf[4]; WORD n;
      k.code=ring[rtail].code; k.qual=ring[rtail].qual; k.secs=ring[rtail].secs; k.micro=ring[rtail].micro;
      k.prevaddr=ring[rtail].prevaddr; k.window=ring[rtail].window; k.target=ring[rtail].target;
      rtail=(rtail+1)%RING;
      /* new search after a pause or in another window */
      { ULONG dt = (k.secs-lastS)>2 ? 0xffffffffUL : (k.secs-lastS)*1000000UL + k.micro - lastM;
        int fresh = (dt>TIMEOUT_MICROS || k.window!=lastWin);
        if(debug){ logs("key "); logd(k.code); logs(" gap "); if(dt==0xffffffffUL) logs(">2s"); else { logd(ms(dt)); logs("ms"); }
          logs(fresh?" new\n":" add\n"); }
        if(fresh) plen=0; }
      lastS=k.secs; lastM=k.micro; lastWin=k.window;
      if(k.code==0x45){ plen=0; prefix[0]=0; dirty=0; continue; }          /* Esc */
      if(k.code==0x41){ if(plen) plen--; prefix[plen]=0; if(!plen){ dirty=0; continue; } }  /* Backspace */
      else {
        struct InputEvent ie; char *p=(char*)&ie; unsigned i; for(i=0;i<sizeof ie;i++) p[i]=0;
        ie.ie_Class=IECLASS_RAWKEY; ie.ie_Code=k.code; ie.ie_Qualifier=k.qual&~IEQUALIFIER_REPEAT; ie.ie_position.ie_addr=k.prevaddr;
        n=MapRawKey(&ie,buf,4,NULL);
        if(n!=1 || (UBYTE)buf[0]<0x20) continue;
        if(plen<MAXPREFIX){ prefix[plen++]=buf[0]; prefix[plen]=0; }
      }
      if(k.target==TGT_WB){ dirty=1; dwin=k.window; }
    }
    /* only search for the latest text: keys typed while Workbench was busy redrawing
       a big drawer are merged into one search */
    if(dirty && plen) sendWB(dwin,prefix);
    if(rtail==rhead) break; }
    logflush();
  }

  ((struct IOStdReq*)ioreq)->io_Command=IND_REMHANDLER; ((struct IOStdReq*)ioreq)->io_Data=&hi;
  DoIO(ioreq);
out:
  restoreRestartTime();
  unpatchASL();
  if(devopen) CloseDevice(ioreq);
  if(timerBase){ timerBase=NULL; CloseDevice(timerReq); }
  if(timerReq) DeleteIORequest(timerReq);
  if(timerPort) DeleteMsgPort(timerPort);
  if(ioreq) DeleteIORequest(ioreq);
  if(inport) DeleteMsgPort(inport);
  if(myport){ if(myport->mp_Node.ln_Name) RemPort(myport); DeleteMsgPort(myport); }
  if(replyPort) DeleteMsgPort(replyPort);
  logflush();
  if(wbBase) CloseLibrary(wbBase);
  if(aslBase) CloseLibrary(aslBase);
  if(keymapBase) CloseLibrary(keymapBase);
  if(intuitionBase) CloseLibrary(intuitionBase);
  if(dosBase) CloseLibrary(dosBase);
  if(wbmsg){ Forbid(); ReplyMsg(wbmsg); }
  return 0;
}
