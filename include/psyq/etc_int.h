/*
 * LIBETC's internal interface: the interrupt dispatcher's entry points and counters, shared by its
 * modules and the libraries that hook it.
 */
#ifndef _PSYQ_ETC_INT_H_
#define _PSYQ_ETC_INT_H_

#include <sys/types.h>
#include <setjmp.h>
#include <libetc.h>
#include "psyq/psx_hw.h"

struct IntrCtl;
typedef void (*IntrCallback)(void);
typedef IntrCallback (*IntrCallbackSetter)(long ch, IntrCallback func);

/* Kernel calls omitted or differently prototyped in kernel.h/libapi.h. */
extern void HookEntryInt(jmp_buf env);
extern void ResetEntryInt(void);
extern long ChangeClearRCnt(long counter, long flag);
#ifndef _LIBAPI_H_
extern int EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void ReturnFromException(void);
extern void ChangeClearPAD(long clearOnVsync);
extern void _96_remove(struct IntrCtl *ctl);
#endif
extern long PAD_init(long mode, long *tbl, long ignoredA, long ignoredB);
extern long PAD_dr(void);

extern void (*InterruptCallback(int irq, void (*f)()))();
extern IntrCallback DMACallback(int ch, void (*f)());
extern int GetIntrMask(void);
extern int SetIntrMask(int mask);

extern IntrCallbackSetter startIntrVSync(void);
extern IntrCallbackSetter startIntrDMA(void);
extern volatile long Vcount;
extern long Hcount;

#endif /* _PSYQ_ETC_INT_H_ */
