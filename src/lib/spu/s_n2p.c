/*
 * Note/pitch conversion for LIBSPU.
 *
 * One octave (12 semitones * 128 fine units = 1536 units) is subdivided into
 * 48 steps of 32 fine units each; each step advances the Q12 ratio by
 * 4155 / 4096 (~2^(1/48)), with linear interpolation across the 32 fine units
 * inside each step.
 */
#include "psyq/spu_int.h"

inline unsigned long _spu_2pitch(unsigned long base, unsigned long diff)
{
	unsigned long factor;
	unsigned long low;
	unsigned long high;
	int step;
	unsigned long frac;
	int i;

	low = base << 12;
	factor = 4155;
	high = base * factor;
	step = diff >> 5;
	frac = diff & 0x1f;
	for (i = 0; i < step; i++) {
		low = base * factor;
		factor *= 4155;
		factor >>= 12;
		high = base * factor;
	}
	return (low + (((high - low) >> 5) * frac)) >> 12;
}

unsigned short _spu_note2pitch(unsigned short center_note, unsigned short center_fine,
                               unsigned short note, unsigned short fine)
{
	int c;
	int n;
	int diff;
	int adiff;
	int oct;
	int rem;
	unsigned short base;
	unsigned long base_pitch;
	unsigned long pitch;

	c = (center_note << 7) + center_fine;
	n = (note << 7) + fine;
	diff = n - c;
	adiff = (diff < 0) ? -diff : diff;
	oct = adiff / 1536;
	rem = adiff % 1536;
	if (diff >= 0) {
		base = 0x1000 << oct;
	} else {
		if (rem != 0) {
			oct++;
			rem = 1536 - rem;
		}
		base = 0x1000 >> oct;
	}
	base_pitch = base;
	pitch = _spu_2pitch(base_pitch, (rem < 0) ? -rem : rem);
	if (pitch > 0x3fff) {
		pitch = 0x3fff;
	}
	return pitch;
}

unsigned long _spu_pitch2note(unsigned short center_note, unsigned short center_fine,
                              unsigned short pitch)
{
	unsigned short inv;
	int top;
	int i;
	int j;
	int oct;
	unsigned long base;
	unsigned long factor;
	unsigned long low;
	unsigned long high;
	unsigned long delta;
	unsigned long d0;
	unsigned long d1;
	unsigned long p0;
	unsigned long p1;
	int step_base;
	int diff;
	int semi;
	int fine;
	int out_note;
	int out_fine;

	inv = ~pitch;
	top = 0;
	for (i = 15; i >= 0; i--) {
		if (((inv >> i) & 1) == 0) {
			top = i;
			break;
		}
	}
	oct = top - 12;
	base = 1 << top;
	factor = 0x1000;
	for (i = 0; i < 48; i++) {
		low = base * factor;
		factor *= 4155;
		factor >>= 12;
		high = base * factor;
		delta = (high - low) >> 5;
		for (j = 0, step_base = i << 5, d0 = 0, d1 = delta; j < 32; j++) {
			p0 = low + d0;
			p1 = low + d1;
			p0 >>= 12;
			p1 >>= 12;
			if ((unsigned long)pitch >= p0 && (unsigned long)pitch < p1) {
				diff = step_base + j;
				goto found;
			}
			d1 += delta;
			d0 += delta;
		}
	}
	diff = 1536;
found:
	semi = diff / 128;
	fine = diff % 128;
	out_note = center_note + semi + oct * 12;
	out_fine = center_fine + fine;
	return (out_note << 8) | out_fine;
}
