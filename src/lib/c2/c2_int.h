/*
 * Routines and conversion flags shared by LIBC2 modules that no kit header declares.
 */
#ifndef _C2_INT_H_
#define _C2_INT_H_

#include <stdarg.h>

/* Conversion flags of the BSD-derived formatted output core (prnt). */
#define LONGARG  0x01
#define LONGDBL  0x02
#define SHORTARG 0x04
#define ALT      0x08
#define LEFT     0x10
#define ZEROPAD  0x20
#define HEXPFX   0x40

/* putchar.s */
void _putchar(int ch);
void _putchar_flash(void);

/* prnt.c */
int prnt(int output, const signed char *format, va_list ap);

#endif
