/* ISO 9660 file lookup for CdSearchFile: the disc's path table and one directory's records. */

#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <libcd.h>
#include "cd_int.h"

#define CD_SECTOR_SIZE		2048
#define CD_PVD_SECTOR		16	/* primary volume descriptor */
#define CD_PVD_PATH_TABLE	140	/* type L path table location in the volume descriptor */
#define CD_NAME_CMP_LEN		12	/* a file name's compared length, with its ";1" version */

/* A directory as the path table lists it, numbered from 1 in table order */
typedef struct {
	int id;			/* its own number */
	int parent;		/* its parent's number; 0 ends the table */
	int loc;		/* sector of its first record */
	char name[32];
} CD_DIR;

static int CD_cachefile(int dir);
static int CD_newmedia(void);
static int CD_searchdir(int parent, char *name);
static int _cmp(char *s1, char *s2);
static int cd_read(int nsector, int sector, u_char *buf);

static int CD_cachedir = 0;		/* the directory whose files CD_file holds */
static int CD_media = -1;		/* CD_nopen when the path table was read */

static CdlFILE CD_file[CdlMAXFILE];
static CD_DIR CD_dir[CdlMAXDIR];
static u_char CD_sector[CD_SECTOR_SIZE];

CdlFILE *CdSearchFile(CdlFILE *fp, char *name)
{
	char tok[32];
	char *p, *q;
	int dir;
	int i;

	if (CD_media != CD_nopen) {
		if (!CD_newmedia())
			return 0;
		CD_media = CD_nopen;
	}
	if (*name != '\\')
		return 0;

	tok[0] = 0;
	dir = 1;
	p = name;
	for (i = 0; i < CdlMAXLEVEL; i++) {
		q = tok;
		while (*p != '\\') {
			if (*p == 0)
				break;
			*q++ = *p++;
		}
		if (*p == 0)
			break;
		p++;
		*q = 0;
		dir = CD_searchdir(dir, tok);
		if (dir == -1) {
			tok[0] = 0;
			break;
		}
	}
	if (i >= CdlMAXLEVEL) {
		if (CD_debug > 0)
			printf("%s: path level (%d) error\n", name, i);
		return 0;
	}
	if (tok[0] == 0) {
		if (CD_debug > 0)
			printf("%s: dir was not found\n", name);
		return 0;
	}
	*q = 0;
	if (!CD_cachefile(dir)) {
		if (CD_debug > 0)
			printf("CdSearchFile: disc error\n");
		return 0;
	}
	if (CD_debug > 1)
		printf("CdSearchFile: searching %s...\n", tok);
	for (i = 0; i < CdlMAXFILE && CD_file[i].name[0]; i++) {
		if (_cmp(CD_file[i].name, tok)) {
			if (CD_debug > 1)
				printf("%s:  found\n", tok);
			*fp = CD_file[i];
			return &CD_file[i];
		}
	}
	if (CD_debug > 0)
		printf("%s: not found\n", tok);
	return 0;
}

static int _cmp(char *s1, char *s2)
{
	return strncmp(s1, s2, CD_NAME_CMP_LEN) == 0;
}

static int CD_newmedia(void)
{
	u_char *p;
	int len;
	int sector;
	int ret;
	int i;

	if ((ret = cd_read(1, CD_PVD_SECTOR, CD_sector)) != 1) {
		if (CD_debug > 0)
			printf("CD_newmedia: Read error in cd_read(PVD)\n");
		return 0;
	}
	if (strncmp((char *)CD_sector + 1, "CD001", 5)) {
		if (CD_debug > 0)
			printf("CD_newmedia: Disc format error in cd_read(PVD)\n");
		return 0;
	}
	memcpy(&sector, &CD_sector[CD_PVD_PATH_TABLE], 4);
	if (cd_read(1, sector, CD_sector) != ret) {
		if (CD_debug > 0)
			printf("CD_newmedia: Read error (PT:%08x)\n", sector);
		return 0;
	}
	if (CD_debug > 1)
		printf("CD_newmedia: sarching dir..\n");

	p = CD_sector;
	i = 0;
	while (i < CdlMAXDIR && p < CD_sector + CD_SECTOR_SIZE && *p) {
		memcpy(&CD_dir[i].loc, p + 2, 4);
		CD_dir[i].parent = p[6];
		CD_dir[i].id = i + 1;
		memcpy(CD_dir[i].name, p + 8, p[0]);
		CD_dir[i].name[p[0]] = 0;
		len = p[0];
		p += 8 + len + (len & 1);
		if (CD_debug > 1)
			printf("\t%08x,%04x,%04x,%s\n", CD_dir[i].loc, CD_dir[i].id,
			       CD_dir[i].parent, CD_dir[i].name);
		i++;
	}
	if (i < CdlMAXDIR)
		CD_dir[i].parent = 0;
	CD_cachedir = 0;
	if (CD_debug > 1)
		printf("CD_newmedia: %d dir entries found\n", i);
	return 1;
}

static int CD_searchdir(int parent, char *name)
{
	int i;

	for (i = 0; i < CdlMAXDIR; i++) {
		if (CD_dir[i].parent == 0)
			return -1;
		if (CD_dir[i].parent == parent && strcmp(name, CD_dir[i].name) == 0)
			return i + 1;
	}
	return -1;
}

static int CD_cachefile(int dir)
{
	u_char *p;
	int sector;
	int i;

	if (dir == CD_cachedir)
		return 1;
	if (cd_read(1, (CD_dir + dir - 1)->loc, CD_sector) != 1) {
		if (CD_debug > 0)
			printf("CD_cachefile: dir not found\n");
		return -1;
	}
	if (CD_debug > 1)
		printf("CD_cachefile: searching...\n");

	p = CD_sector;
	i = 0;
	while (i < CdlMAXFILE && p < CD_sector + CD_SECTOR_SIZE && *p) {
		memcpy(&sector, p + 2, 4);
		CdIntToPos(sector, &CD_file[i].pos);
		memcpy(&CD_file[i].size, p + 10, 4);
		switch (i) {
		case 0:
			strcpy(CD_file[0].name, ".");
			break;
		case 1:
			strcpy(CD_file[1].name, "..");
			break;
		default:
			memcpy(CD_file[i].name, p + 33, p[32]);
			CD_file[i].name[p[32]] = 0;
			break;
		}
		if (CD_debug > 1)
			printf("\t(%02x:%02x:%02x) %8d %s\n", CD_file[i].pos.minute,
			       CD_file[i].pos.second, CD_file[i].pos.sector,
			       CD_file[i].size, CD_file[i].name);
		p += p[0];
		i++;
	}
	CD_cachedir = dir;
	if (i < CdlMAXFILE)
		CD_file[i].name[0] = 0;
	if (CD_debug > 1)
		printf("CD_cachefile: %d files found\n", i);
	return 1;
}

static int cd_read(int nsector, int sector, u_char *buf)
{
	CdlLOC pos;

	CdIntToPos(sector, &pos);
	CdControl(CdlSetloc, (u_char *)&pos, 0);
	CdRead(nsector, (u_long *)buf, CdlModeSpeed);
	return CdReadSync(0, 0) == 0;
}

