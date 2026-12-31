/* Last two packet-copy helpers of an otherwise unrecovered original unit. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "dd/effects.h"

POLY_F4 wall_quads[4];
SVECTOR effect_wall_vertices[16];
POLY_FT4 effect_wall_textures[4];
PACKET *submit_cached_flat_die_face(POLY_F4 *src, PACKET *packet_arg, GsOT *ot, int depth)
{
    POLY_F4 *packet = (POLY_F4 *)packet_arg;
    u_long *entry;
    setPolyF4(packet);
    *packet=*src;
    entry=(u_long *)ot->org+depth;
    packet->tag=(*entry & 0xffffff) | (5<<24);
    *entry=(u_long)packet & 0xffffff;
    packet++;
    return (PACKET *)packet;
}
PACKET *submit_cached_textured_die_face(POLY_FT4 *src, PACKET *packet_arg, GsOT *ot, int depth)
{
    POLY_FT4 *packet = (POLY_FT4 *)packet_arg;
    u_long *entry;
    setPolyFT4(packet);
    *packet=*src;
    entry=(u_long *)ot->org+depth;
    packet->tag=(*entry & 0xffffff) | (9<<24);
    *entry=(u_long)packet & 0xffffff;
    packet++;
    return (PACKET *)packet;
}
