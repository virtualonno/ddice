/* LIBGPU KROM2TIM: Shift-JIS string to 4-bit TIM image conversion using the PS1 BIOS kanji font ROM. */

#include <sys/types.h>
#include <stdio.h>
#include <memory.h>
#include <libapi.h>
#include <libgte.h>
#include <libgpu.h>
#include "gpu_int.h"

int GetTimSize(u_char *sjis)
{
	int num;
	int size;

	num = 0;
	while (*sjis != '\0' && num < 256) {
		if (*sjis == '\n') {
			num = (num / 16 + 1) * 16;
			sjis++;
		} else {
			if (*sjis >= 0x81 && *sjis <= 0x98) {
				sjis += 2;
			} else {
				sjis++;
			}
			num++;
		}
	}
	if (num < 16) {
		size = num * 32;
	} else {
		size = ((num - 1) / 16 + 1) * 512;
	}
	return (size + 16) * 4;
}

int Krom2Tim(u_char *sjis, u_long *taddr, int dx, int dy, int cdx, int cdy, u_int fg, u_int bg)
{
	u_short kbuf[256][16];
	u_short tbuf[32768];
	int num;
	int idx;
	int i, j, k, l;
	int flg;
	int size;
	u_short code;
	u_char *addr;

	num = 0;
	bzero((u_char *)kbuf, sizeof(kbuf));
	bzero((u_char *)tbuf, sizeof(tbuf));

	idx = 0;
	while (*sjis != '\0' && num < 256) {
		if (*sjis == '\n') {
			num = (num / 16 + 1) * 16;
			sjis++;
		} else {
			if (*sjis >= 0x81 && *sjis <= 0x98) {
				code = (sjis[0] << 8) | sjis[1];
				sjis += 2;
			} else {
				code = hankanjitrans(*sjis);
				if (code == 0) {
					return -1;
				}
				sjis++;
			}
			if (code >= 0x8140 && code <= 0x84be) {
				addr = (u_char *)Krom2RawAdd(0x8140);
			} else if (code >= 0x889f && code <= 0x9872) {
				addr = (u_char *)Krom2RawAdd(0x889f);
			} else {
				printf("bad sjis code 0x%x\n", code);
				return -1;
			}
			bcopy(addr + kanjitrans(code) * 30, (u_char *)kbuf[num], 30);
			num++;
		}
	}

	for (k = 0; k < 16; k++) {
		for (i = 0; i < 16; i++) {
			for (j = 0; j < 16; j++, idx += 4) {
				int n = k * 16 + j;
				flg = (n < num);
				if (flg) {
					tbuf[idx] = ((kbuf[n][i] >> 7) & 1)
					          | (((kbuf[n][i] >> 6) & 1) << 4)
					          | (((kbuf[n][i] >> 5) & 1) << 8)
					          | (((kbuf[n][i] >> 4) & 1) << 12);
					tbuf[idx + 1] = ((kbuf[n][i] >> 3) & 1)
					              | (((kbuf[n][i] >> 2) & 1) << 4)
					              | (((kbuf[n][i] >> 1) & 1) << 8)
					              | (((kbuf[n][i] >> 0) & 1) << 12);
					tbuf[idx + 2] = ((kbuf[n][i] >> 15) & 1)
					              | (((kbuf[n][i] >> 14) & 1) << 4)
					              | (((kbuf[n][i] >> 13) & 1) << 8)
					              | (((kbuf[n][i] >> 12) & 1) << 12);
					tbuf[idx + 3] = ((kbuf[n][i] >> 11) & 1)
					              | (((kbuf[n][i] >> 10) & 1) << 4)
					              | (((kbuf[n][i] >> 9) & 1) << 8)
					              | (((kbuf[n][i] >> 8) & 1) << 12);
				}
			}
		}
		if (!flg) {
			break;
		}
	}

	if (num < 16) {
		size = num * 32;
	} else {
		size = ((num - 1) / 16 + 1) * 512;
	}

	bzero((u_char *)taddr, (size + 16) * 4);
	taddr[0] = 0x10;
	taddr[1] = 0x08;
	taddr[2] = 44;
	taddr[3] = (cdy << 16) | cdx;
	taddr[4] = (1 << 16) | 16;
	taddr[5] = (fg << 16) | bg;
	taddr[13] = (size + 3) * 4;
	taddr[14] = (dy << 16) | dx;
	taddr[15] = ((((num - 1) / 16 + 1) * 16) << 16)
	          | ((num <= 16) ? (((num - 1) % 16 + 1) * 4) : 64);

	if (num < 16) {
		l = 0;
		j = 0;
		for (i = 0; i < size; ) {
			if (l % 64 >= num * 4) {
				j++;
				l = j * 64;
			}
			taddr[i++ + 16] = tbuf[l] | (tbuf[l + 1] << 16);
			l += 2;
		}
	} else {
		for (i = 0; i < size * 2; i += 2) {
			taddr[i / 2 + 16] = tbuf[i] | (tbuf[i + 1] << 16);
		}
	}

	return 0;
}
