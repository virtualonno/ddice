/*
 * Internal auto-volume callback and voice-fade prototypes for LIBSND.
 * Kept separate from <libsnd.h> because Sony compiled SsUtAutoVol returning int.
 */
#ifndef _PSYQ_SND_AUTOVOL_H_
#define _PSYQ_SND_AUTOVOL_H_

extern void (*_autovol)(int);
extern void SeAutoVol(short vc, short start_vol, short end_vol, short delta_time);
extern void SetAutoVol(int vc);

#endif /* _PSYQ_SND_AUTOVOL_H_ */
