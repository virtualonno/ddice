/* Software packet construction; GTE operations use the PsyQ library calls. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/player.h"

#include "dd/dice.h"

POLY_F3 *sort_mesh_f3(struct MESH_F3 *src, SVECTOR *vertices, SVECTOR *normals, POLY_F3 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_F3 *packet = (union PACKED_POLY_F3 *)buffer;
	long p, flag, clip;
	struct GTE_DEPTH gte;
	u_long *entry;
	for (i = 0; i < count; i++, src++) {
		clip = RotAverageNclip3(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, &packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &p, &gte.depth, &flag);
		if (flag >= 0 && clip > 0) {
			packet->words.color = src->color.word;
			entry = (u_long *)ot->org + (gte.depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (4 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

POLY_F4 *sort_mesh_f4(struct MESH_F4 *src, SVECTOR *vertices, SVECTOR *normals, POLY_F4 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_F4 *packet = (union PACKED_POLY_F4 *)buffer;
	long p, flag, clip;
	struct GTE_DEPTH gte;
	u_long *entry;
	for (i = 0; i < count; i++, src++) {
		clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, vertices + src->v3,
			&packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &packet->words.xy3, &p, &gte.depth, &flag);
		if (flag >= 0 && clip > 0) {
			packet->words.color = src->color.word;
			entry = (u_long *)ot->org + (gte.depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (5 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

POLY_F4 *sort_lit_mesh_f4(struct MESH_F4 *src, SVECTOR *vertices, SVECTOR *normals, POLY_F4 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_F4 *packet = (union PACKED_POLY_F4 *)buffer;
	long p, depth, flag, clip;
	u_long *entry;
	for (i = 0; i < count; i++, src++) {
		clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, vertices + src->v3,
			&packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &packet->words.xy3, &p, &depth, &flag);
		if (flag >= 0 && clip > 0) {
			NormalColorCol(normals + src->normal, &src->color.cvec, &packet->cv.cvec);
			entry = (u_long *)ot->org + (depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (5 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

POLY_F4 *sort_translucent_lit_mesh_f4(struct MESH_F4 *src, SVECTOR *vertices, SVECTOR *normals, POLY_F4 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_F4 *packet = (union PACKED_POLY_F4 *)buffer;
	long p, depth, flag, clip;
	u_long *entry;
	setSemiTrans(&packet->poly, 1);
	for (i = 0; i < count; i++, src++) {
		clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, vertices + src->v3,
			&packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &packet->words.xy3, &p, &depth, &flag);
		if (flag >= 0 && clip > 0) {
			NormalColorCol(normals + src->normal, &src->color.cvec, &packet->cv.cvec);
			entry = (u_long *)ot->org + (depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (5 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

POLY_FT4 *sort_lit_mesh_ft4(struct MESH_FT4 *src, SVECTOR *vertices, SVECTOR *normals, POLY_FT4 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_FT4 *packet = (union PACKED_POLY_FT4 *)buffer;
	CVECTOR color;
	long p, depth, flag, clip;
	u_long *entry;
	setPolyFT4(&packet->poly);
	setRGB0(&packet->poly, 128, 128, 128);
	color = packet->cv.cvec;
	for (i = 0; i < count; i++, src++) {
		clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, vertices + src->v3,
			&packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &packet->words.xy3, &p, &depth, &flag);
		if (flag >= 0 && clip > 0) {
			packet->words.uv0 = src->uv0;
			packet->words.uv1 = src->uv1;
			packet->words.uv2 = src->uv2;
			packet->words.uv3 = src->uv3;
			NormalColorCol(normals + src->normal, &color, &packet->cv.cvec);
			entry = (u_long *)ot->org + (depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (9 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

POLY_FT4 *sort_translucent_lit_mesh_ft4(struct MESH_FT4 *src, SVECTOR *vertices, SVECTOR *normals, POLY_FT4 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_FT4 *packet = (union PACKED_POLY_FT4 *)buffer;
	CVECTOR color;
	long p, depth, flag, clip;
	u_long *entry;
	setPolyFT4(&packet->poly);
	setSemiTrans(&packet->poly, 1);
	setRGB0(&packet->poly, 128, 128, 128);
	color = packet->cv.cvec;
	for (i = 0; i < count; i++, src++) {
		clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, vertices + src->v3,
			&packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &packet->words.xy3, &p, &depth, &flag);
		if (flag >= 0 && clip > 0) {
			packet->words.uv0 = src->uv0;
			packet->words.uv1 = src->uv1;
			packet->words.uv2 = src->uv2;
			packet->words.uv3 = src->uv3;
			NormalColorCol(normals + src->normal, &color, &packet->cv.cvec);
			entry = (u_long *)ot->org + (depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (9 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

POLY_FT4 *sort_mesh_ft4(struct MESH_FT4 *src, SVECTOR *vertices, SVECTOR *normals, POLY_FT4 *buffer, int count, int shift, GsOT *ot)
{
	int i;
	union PACKED_POLY_FT4 *packet = (union PACKED_POLY_FT4 *)buffer;
	CVECTOR color;
	long p, flag, clip;
	struct GTE_DEPTH gte;
	u_long *entry;
	color = packet->cv.cvec;
	for (i = 0; i < count; i++, src++) {
		setPolyFT4(&packet->poly);
		setRGB0(&packet->poly, 128, 128, 128);
		clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
			vertices + src->v2, vertices + src->v3,
			&packet->words.xy0, &packet->words.xy1,
			&packet->words.xy2, &packet->words.xy3, &p, &gte.depth, &flag);
		if (flag >= 0 && clip > 0) {
			packet->words.uv0 = src->uv0;
			packet->words.uv1 = src->uv1;
			packet->words.uv2 = src->uv2;
			packet->words.uv3 = src->uv3;
			entry = (u_long *)ot->org + (gte.depth >> shift);
			packet->poly.tag = (*entry & 0xffffff) | (9 << 24);
			*entry = (u_long)packet & 0xffffff;
			packet++;
		}
	}
	return &packet->poly;
}

PACKET *demo_sort_lit_die_face_ft4(u_long *raw_src, SVECTOR *vertices, SVECTOR *normals, PACKET *buffer, int die_index, int shift, GsOT *ot, int face)
{
	struct MESH_FT4 *src = (struct MESH_FT4 *)raw_src;
	union PACKED_POLY_FT4 *packet = (union PACKED_POLY_FT4 *)buffer;
	struct DEMO_DICE_MODEL *die = &demo_dice_pool[die_index];
	POLY_F4 *flat = &demo_dice_pool[die_index].untextured[face];
	CVECTOR color;
	long p, depth, flag, clip;
	u_long *entry;
	setPolyFT4(&packet->poly);
	setRGB0(&packet->poly, 128, 128, 128);
	color = packet->cv.cvec;
	clip = RotAverageNclip4(vertices + src->v0, vertices + src->v1,
		vertices + src->v2, vertices + src->v3,
		&packet->words.xy0, &packet->words.xy1,
		&packet->words.xy2, &packet->words.xy3, &p, &depth, &flag);
	if (flag < 0 || clip <= 0) {
		die->depth[face] = -1;
		return (PACKET *)packet;
	}
	packet->words.uv0 = src->uv0;
	packet->words.uv1 = src->uv1;
	packet->words.uv2 = src->uv2;
	packet->words.uv3 = src->uv3;
	flat->x0 = packet->poly.x0; flat->y0 = packet->poly.y0;
	flat->x1 = packet->poly.x1; flat->y1 = packet->poly.y1;
	flat->x2 = packet->poly.x2; flat->y2 = packet->poly.y2;
	flat->x3 = packet->poly.x3; flat->y3 = packet->poly.y3;
	NormalColorCol(normals + src->normal, &color, &packet->cv.cvec);
	die->polygons[face] = packet->poly;
	die->depth[face] = die->depth[0] = depth / 16;
	entry = (u_long *)ot->org + (depth >> shift);
	packet->poly.tag = (*entry & 0xffffff) | (9 << 24);
	*entry = (u_long)packet & 0xffffff;
	packet++;
	return (PACKET *)packet;
}
