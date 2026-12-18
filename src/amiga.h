typedef unsigned char UBYTE; typedef signed char BYTE; typedef unsigned short UWORD; typedef short WORD;
typedef unsigned long ULONG; typedef long LONG; typedef void *APTR; typedef char *STRPTR; typedef const char *CONST_STRPTR;
typedef int BOOL;
#define NULL ((void*)0)
struct Node { struct Node *ln_Succ,*ln_Pred; UBYTE ln_Type; BYTE ln_Pri; char *ln_Name; };
struct MinNode { struct MinNode *mln_Succ,*mln_Pred; };
struct List { struct Node *lh_Head,*lh_Tail,*lh_TailPred; UBYTE lh_Type, l_pad; };
struct MsgPort { struct Node mp_Node; UBYTE mp_Flags, mp_SigBit; APTR mp_SigTask; struct List mp_MsgList; };
struct Message { struct Node mn_Node; struct MsgPort *mn_ReplyPort; UWORD mn_Length; };
struct IOStdReq { struct Message io_Message; APTR io_Device, io_Unit; UWORD io_Command; UBYTE io_Flags; BYTE io_Error;
  ULONG io_Actual, io_Length; APTR io_Data; ULONG io_Offset; };
struct timeval { ULONG tv_secs, tv_micro; };
struct InputEvent { struct InputEvent *ie_NextEvent; UBYTE ie_Class, ie_SubClass; UWORD ie_Code, ie_Qualifier;
  union { struct { WORD ie_x, ie_y; } ie_xy; APTR ie_addr; } ie_position; struct timeval ie_TimeStamp; };
struct Interrupt { struct Node is_Node; APTR is_Data; void (*is_Code)(void); };
#define NT_MESSAGE 5
#define NT_INTERRUPT 2
#define MEMF_PUBLIC 1
#define MEMF_CLEAR 0x10000
#define SIGBREAKF_CTRL_C (1<<12)
#define IECLASS_RAWKEY 1
#define IECODE_UP_PREFIX 0x80
#define IEQUALIFIER_LSHIFT 1
#define IEQUALIFIER_RSHIFT 2
#define IEQUALIFIER_CAPSLOCK 4
#define IEQUALIFIER_CONTROL 8
#define IEQUALIFIER_LALT 0x10
#define IEQUALIFIER_RALT 0x20
#define IEQUALIFIER_LCOMMAND 0x40
#define IEQUALIFIER_RCOMMAND 0x80
#define IEQUALIFIER_REPEAT 0x200
#define IND_ADDHANDLER 9
#define IND_REMHANDLER 10
extern APTR execBase, dosBase, keymapBase, intuitionBase, wbBase, aslBase, iconBase, timerBase;
#include "lvo.h"
