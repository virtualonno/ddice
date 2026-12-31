/* CD-ROM, CD-DA, and file-loading prototypes without tentative COMMON storage. */
#ifndef DD_CD_API_H
#define DD_CD_API_H

#include <sys/types.h>

extern int disk_type;
extern int toc_count;

void cd_init(void);
void cd_set_vol(int vol);
void cd_fade(int step);
void cd_set_vol2(short left, short right);
int cd_check_toc(void);
void cd_disk_check(void);
int cd_status(void);
void cd_set_da(void);
void cd_play(int track);
void cd_play_file(char *name);
void cd_mute(void);
void cd_pause(void);
int cd_boot_a(void);
int cd_boot_b(void);
void cd_boot_c(short vol);
void load_tmd(void);
void load_dice(void);
void load_grid(void);
void load_tims(void);
void load_snd(void);
void load_all(void);
void load_file(char *name, u_long *addr);
void load_snd_cd(void);

#endif /* DD_CD_API_H */
