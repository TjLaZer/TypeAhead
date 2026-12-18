/* generated */
static inline APTR OpenLibrary(CONST_STRPTR name, ULONG ver) {
  register CONST_STRPTR _name __asm__("a1") = name;
  register ULONG _ver __asm__("d0") = ver;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -552(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_name), "+r"(_ver) : "r"(execBase) : "d1", "a0", "cc", "memory");
  return (APTR)_ver;
}
static inline void CloseLibrary(APTR lib) {
  register APTR _lib __asm__("a1") = lib;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -414(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_lib) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline APTR FindTask(CONST_STRPTR name) {
  register CONST_STRPTR _name __asm__("a1") = name;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -294(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_name) : "r"(execBase) : "d1", "a0", "cc", "memory");
  return (APTR)_d0;
}
static inline LONG AllocSignal(LONG sig) {
  register LONG _sig __asm__("d0") = sig;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -330(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_sig) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
  return (LONG)_sig;
}
static inline void FreeSignal(LONG sig) {
  register LONG _sig __asm__("d0") = sig;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -336(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_sig) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
}
static inline void Signal(APTR task, ULONG sigs) {
  register APTR _task __asm__("a1") = task;
  register ULONG _sigs __asm__("d0") = sigs;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -324(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_task), "+r"(_sigs) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline ULONG Wait(ULONG sigs) {
  register ULONG _sigs __asm__("d0") = sigs;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -318(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_sigs) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
  return (ULONG)_sigs;
}
static inline ULONG SetSignal(ULONG newsig, ULONG mask) {
  register ULONG _newsig __asm__("d0") = newsig;
  register ULONG _mask __asm__("d1") = mask;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -306(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_newsig), "+r"(_mask) : "r"(execBase) : "a0", "a1", "cc", "memory");
  return (ULONG)_newsig;
}
static inline APTR CreateMsgPort(void) {
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -666(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline void DeleteMsgPort(APTR port) {
  register APTR _port __asm__("a0") = port;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -672(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_port) : "r"(execBase) : "d1", "a1", "cc", "memory");
}
static inline APTR GetMsg(APTR port) {
  register APTR _port __asm__("a0") = port;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -372(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_port) : "r"(execBase) : "d1", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline void PutMsg(APTR port, APTR msg) {
  register APTR _port __asm__("a0") = port;
  register APTR _msg __asm__("a1") = msg;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -366(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_port), "+r"(_msg) : "r"(execBase) : "d1", "cc", "memory");
}
static inline void ReplyMsg(APTR msg) {
  register APTR _msg __asm__("a1") = msg;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -378(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_msg) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline APTR WaitPort(APTR port) {
  register APTR _port __asm__("a0") = port;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -384(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_port) : "r"(execBase) : "d1", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline APTR CreateIORequest(APTR port, ULONG size) {
  register APTR _port __asm__("a0") = port;
  register ULONG _size __asm__("d0") = size;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -654(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_port), "+r"(_size) : "r"(execBase) : "d1", "a1", "cc", "memory");
  return (APTR)_size;
}
static inline void DeleteIORequest(APTR io) {
  register APTR _io __asm__("a0") = io;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -660(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_io) : "r"(execBase) : "d1", "a1", "cc", "memory");
}
static inline LONG OpenDevice(CONST_STRPTR name, ULONG unit, APTR io, ULONG flags) {
  register CONST_STRPTR _name __asm__("a0") = name;
  register ULONG _unit __asm__("d0") = unit;
  register APTR _io __asm__("a1") = io;
  register ULONG _flags __asm__("d1") = flags;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %4,%%a6\n\tjsr -444(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_name), "+r"(_unit), "+r"(_io), "+r"(_flags) : "r"(execBase) : "cc", "memory");
  return (LONG)_unit;
}
static inline void CloseDevice(APTR io) {
  register APTR _io __asm__("a1") = io;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -450(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_io) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline LONG DoIO(APTR io) {
  register APTR _io __asm__("a1") = io;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -456(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_io) : "r"(execBase) : "d1", "a0", "cc", "memory");
  return (LONG)_d0;
}
static inline void Forbid(void) {
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -132(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
}
static inline void Permit(void) {
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -138(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
}
static inline APTR FindPort(CONST_STRPTR name) {
  register CONST_STRPTR _name __asm__("a1") = name;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -390(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_name) : "r"(execBase) : "d1", "a0", "cc", "memory");
  return (APTR)_d0;
}
static inline void AddPort(APTR port) {
  register APTR _port __asm__("a1") = port;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -354(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_port) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline void RemPort(APTR port) {
  register APTR _port __asm__("a1") = port;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -360(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_port) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline APTR AllocVec(ULONG size, ULONG req) {
  register ULONG _size __asm__("d0") = size;
  register ULONG _req __asm__("d1") = req;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -684(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_size), "+r"(_req) : "r"(execBase) : "a0", "a1", "cc", "memory");
  return (APTR)_size;
}
static inline void FreeVec(APTR mem) {
  register APTR _mem __asm__("a1") = mem;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -690(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_mem) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline void AddTail(APTR list, APTR node) {
  register APTR _list __asm__("a0") = list;
  register APTR _node __asm__("a1") = node;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -246(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_list), "+r"(_node) : "r"(execBase) : "d1", "cc", "memory");
}
static inline void Remove(APTR node) {
  register APTR _node __asm__("a1") = node;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -252(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_node) : "r"(execBase) : "d1", "a0", "cc", "memory");
}
static inline APTR SetFunction(APTR lib, LONG off, APTR fn) {
  register APTR _lib __asm__("a1") = lib;
  register LONG _off __asm__("a0") = off;
  register APTR _fn __asm__("d0") = fn;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -420(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_lib), "+r"(_off), "+r"(_fn) : "r"(execBase) : "d1", "cc", "memory");
  return (APTR)_fn;
}
static inline void CacheClearU(void) {
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -636(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0) : "r"(execBase) : "d1", "a0", "a1", "cc", "memory");
}
static inline APTR FindResident(CONST_STRPTR name) {
  register CONST_STRPTR _name __asm__("a1") = name;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -96(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_name) : "r"(execBase) : "d1", "a0", "cc", "memory");
  return (APTR)_d0;
}
static inline LONG WorkbenchControlA(CONST_STRPTR name, APTR tags) {
  register CONST_STRPTR _name __asm__("a0") = name;
  register APTR _tags __asm__("a1") = tags;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -108(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_name), "+r"(_tags) : "r"(wbBase) : "d1", "cc", "memory");
  return (LONG)_d0;
}
static inline void StartWorkbench(ULONG flags, ULONG path) {
  register ULONG _flags __asm__("d0") = flags;
  register ULONG _path __asm__("d1") = path;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -42(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_flags), "+r"(_path) : "r"(wbBase) : "a0", "a1", "cc", "memory");
}
static inline APTR AllocAslRequest(ULONG type, APTR tags) {
  register ULONG _type __asm__("d0") = type;
  register APTR _tags __asm__("a0") = tags;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -48(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_type), "+r"(_tags) : "r"(aslBase) : "d1", "a1", "cc", "memory");
  return (APTR)_type;
}
static inline void FreeAslRequest(APTR req) {
  register APTR _req __asm__("a0") = req;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -54(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_req) : "r"(aslBase) : "d1", "a1", "cc", "memory");
}
static inline BOOL AslRequest(APTR req, APTR tags) {
  register APTR _req __asm__("a0") = req;
  register APTR _tags __asm__("a1") = tags;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -60(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_req), "+r"(_tags) : "r"(aslBase) : "d1", "cc", "memory");
  return (BOOL)_d0;
}
static inline void GetSysTime(APTR tv) {
  register APTR _tv __asm__("a0") = tv;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -66(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_tv) : "r"(timerBase) : "d1", "a1", "cc", "memory");
}
static inline WORD MapRawKey(APTR ie, STRPTR buf, LONG len, APTR km) {
  register APTR _ie __asm__("a0") = ie;
  register STRPTR _buf __asm__("a1") = buf;
  register LONG _len __asm__("d1") = len;
  register APTR _km __asm__("a2") = km;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %4,%%a6\n\tjsr -42(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_ie), "+r"(_buf), "+r"(_len) : "r"(keymapBase), "r"(_km) : "cc", "memory");
  return (WORD)_d0;
}
static inline LONG PutStr(CONST_STRPTR s) {
  register CONST_STRPTR _s __asm__("d1") = s;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -948(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_s) : "r"(dosBase) : "a0", "a1", "cc", "memory");
  return (LONG)_d0;
}
static inline LONG Execute(CONST_STRPTR c, APTR i, APTR o) {
  register CONST_STRPTR _c __asm__("d1") = c;
  register APTR _i __asm__("d2") = i;
  register APTR _o __asm__("d3") = o;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -222(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_c) : "r"(dosBase), "r"(_i), "r"(_o) : "a0", "a1", "cc", "memory");
  return (LONG)_d0;
}
static inline APTR CurrentDir(APTR l) {
  register APTR _l __asm__("d1") = l;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -126(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_l) : "r"(dosBase) : "a0", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline APTR GetDiskObject(CONST_STRPTR n) {
  register CONST_STRPTR _n __asm__("a0") = n;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -78(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_n) : "r"(iconBase) : "d1", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline void FreeDiskObject(APTR d) {
  register APTR _d __asm__("a0") = d;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -90(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_d) : "r"(iconBase) : "d1", "a1", "cc", "memory");
}
static inline STRPTR FindToolType(APTR t, CONST_STRPTR n) {
  register APTR _t __asm__("a0") = t;
  register CONST_STRPTR _n __asm__("a1") = n;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -96(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_t), "+r"(_n) : "r"(iconBase) : "d1", "cc", "memory");
  return (STRPTR)_d0;
}
static inline APTR LoadSeg(CONST_STRPTR n) {
  register CONST_STRPTR _n __asm__("d1") = n;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -150(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_n) : "r"(dosBase) : "a0", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline APTR InitResident(APTR rt, APTR seg) {
  register APTR _rt __asm__("a1") = rt;
  register APTR _seg __asm__("d1") = seg;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -102(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_rt), "+r"(_seg) : "r"(execBase) : "a0", "cc", "memory");
  return (APTR)_d0;
}
static inline void Enqueue(APTR list, APTR node) {
  register APTR _list __asm__("a0") = list;
  register APTR _node __asm__("a1") = node;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %3,%%a6\n\tjsr -270(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_list), "+r"(_node) : "r"(execBase) : "d1", "cc", "memory");
}
static inline void Delay(LONG t) {
  register LONG _t __asm__("d1") = t;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -198(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_t) : "r"(dosBase) : "a0", "a1", "cc", "memory");
}
static inline APTR Open(CONST_STRPTR n, LONG m) {
  register CONST_STRPTR _n __asm__("d1") = n;
  register LONG _m __asm__("d2") = m;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -30(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_n) : "r"(dosBase), "r"(_m) : "a0", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline LONG Read(APTR f, APTR b, LONG l) {
  register APTR _f __asm__("d1") = f;
  register APTR _b __asm__("d2") = b;
  register LONG _l __asm__("d3") = l;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -42(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_f) : "r"(dosBase), "r"(_b), "r"(_l) : "a0", "a1", "cc", "memory");
  return (LONG)_d0;
}
static inline LONG Close(APTR f) {
  register APTR _f __asm__("d1") = f;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -36(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_f) : "r"(dosBase) : "a0", "a1", "cc", "memory");
  return (LONG)_d0;
}
static inline LONG Write(APTR f, APTR b, LONG l) {
  register APTR _f __asm__("d1") = f;
  register APTR _b __asm__("d2") = b;
  register LONG _l __asm__("d3") = l;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -48(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_f) : "r"(dosBase), "r"(_b), "r"(_l) : "a0", "a1", "cc", "memory");
  return (LONG)_d0;
}
static inline APTR ReadArgs(CONST_STRPTR t, APTR a, APTR r) {
  register CONST_STRPTR _t __asm__("d1") = t;
  register APTR _a __asm__("d2") = a;
  register APTR _r __asm__("d3") = r;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -798(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_t) : "r"(dosBase), "r"(_a), "r"(_r) : "a0", "a1", "cc", "memory");
  return (APTR)_d0;
}
static inline void FreeArgs(APTR r) {
  register APTR _r __asm__("d1") = r;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -858(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_r) : "r"(dosBase) : "a0", "a1", "cc", "memory");
}
static inline ULONG LockIBase(ULONG v) {
  register ULONG _v __asm__("d0") = v;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %1,%%a6\n\tjsr -414(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_v) : "r"(intuitionBase) : "d1", "a0", "a1", "cc", "memory");
  return (ULONG)_v;
}
static inline void UnlockIBase(ULONG l) {
  register ULONG _l __asm__("a0") = l;
  register ULONG _d0 __asm__("d0") = 0;
  __asm__ volatile("move.l %%a6,-(%%sp)\n\tmove.l %2,%%a6\n\tjsr -420(%%a6)\n\tmove.l (%%sp)+,%%a6" : "+r"(_d0), "+r"(_l) : "r"(intuitionBase) : "d1", "a1", "cc", "memory");
}
