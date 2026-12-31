/*
 * Internal kernel stub and patch interfaces for LIBAPI.
 */
#ifndef _PSYQ_API_INT_H_
#define _PSYQ_API_INT_H_

/* An entry of the kernel's interrupt chains, as SysEnqIntRP and SysDeqIntRP take it. */
struct IntrChainEntry {
    struct IntrChainEntry *next;
    long (*handler)(void);
    long (*check)(void);
    long unused; /* zeroed by setup_patch_rp; nothing in the program reads it */
};

#define PAD_INTR_PRIORITY 1

extern void _remove_ChgclrPAD(void);
extern void _send_pad(void);

extern void _patch_pad(void);
extern long PAD_init2(long mode, long *tbl, long ignoredA, long ignoredB);
extern long InitPAD2(char *bufA, long lenA, char *bufB, long lenB);
extern long StartPAD2(void);
extern void StopPAD2(void);
extern void SysEnqIntRP(int priority, struct IntrChainEntry *chain);
extern void SysDeqIntRP(int priority, struct IntrChainEntry *chain);
extern long ReadInitPadFlag(void);

/* Internal kernel stub and patch interfaces for LIBCARD. */
extern void InitCARD2(long val);
extern long StartCARD2(void);
extern long StopCARD2(void);
extern void _patch_card(void);
extern void _patch_card2(void);
extern void _ExitCard(void);
extern void _copy_memcard_patch(void);

/* Circular free-list block header shared by InitHeap3, malloc3, and free3. */
typedef struct HEADER {
    struct HEADER *ptr;
    unsigned long size;
} HEADER;

extern HEADER *_freep;

#endif /* _PSYQ_API_INT_H_ */
