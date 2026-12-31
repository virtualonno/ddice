#ifndef DD_CONTROLS_H
#define DD_CONTROLS_H

#include "dd/config.h"

/* PlayStation face-button assignment (Circle vs Cross confirm cycle). */
#if DD_CIRCLE_CONFIRM
#define DD_PAD_CONFIRM 0x20
#define DD_PAD_CANCEL  0x40
#define DD_PAD_ALT     0x10
#define DD_PAD_AUX     0x80
#define DD_CANCEL_ICON_COLOR 1
#define DD_FACE_GLYPH_COLOR_TYPE int
#define DD_FACE_GLYPH_COLOR(ch) ((ch) - 1)
#else
#define DD_PAD_CONFIRM 0x40
#define DD_PAD_CANCEL  0x10
#define DD_PAD_ALT     0x80
#define DD_PAD_AUX     0x20
#define DD_CANCEL_ICON_COLOR 2
#define DD_FACE_GLYPH_COLOR_TYPE short
#define DD_FACE_GLYPH_COLOR(ch) ((short)((ch) % 4))
#endif

#define DD_PAD_START_CONFIRM  (0x800 | DD_PAD_CONFIRM)
#define DD_PAD_CONFIRM_CANCEL (DD_PAD_CONFIRM | DD_PAD_CANCEL)
#define DD_PAD_FACE_ANY       (DD_PAD_CONFIRM | DD_PAD_CANCEL | DD_PAD_ALT)
#define DD_PAD_DPAD_CONFIRM   (0xf000 | DD_PAD_CONFIRM)

/* Movie/title skip check (Start-only on XI vs Start + face buttons elsewhere). */
#if DD_FACE_BUTTON_SKIP
#define DD_MOVIE_SKIP_PRESSED(end) \
	((end) != DD_END_START \
		? (padread() & (PADstart | PADRup | PADRright | PADRdown | PADRleft)) \
		: (padread() & PADstart))
#else
#define DD_MOVIE_SKIP_PRESSED(end) (padread() & PADstart)
#endif

#endif /* DD_CONTROLS_H */
