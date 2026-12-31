# Gouraud-shaded triangles with flat normals: transform, cull, light, depth cue and link packets.

#include "psyq/gtereg_gas.h"
.set noreorder
.text
.globl GsTMDfastF3GLFG

# In: a0 polygons, a1 vertices, a2 normals, a3 packet
# Out: v0 next packet.
GsTMDfastF3GLFG:
    addiu $29,$29,-8
    lw    $15,24($29)
    lw    $2,28($29)
    lw    $3,32($29)
    lw    $8,36($29)
    addu  $10,$4,$0
    sw    $16,0($29)
    lw    $3,4($3)
    addu  $11,$0,$0
    sw    $2,12($8)
    blez  $15,.Ldone
    sw    $3,16($8)
    addiu $24,$8,36
    lui   $16,0x8000
    addiu $14,$8,24
    lui   $13,0x00ff
    ori   $13,$13,0xffff
    lui   $25,0x0600
    addiu $9,$4,16
.Ltriangle:
    lhu   $4,2($9)
    lhu   $3,4($9)
    lhu   $2,6($9)
    sll   $4,$4,3
    addu  $4,$5,$4
    sll   $3,$3,3
    addu  $3,$5,$3
    sll   $2,$2,3
    addu  $2,$5,$2
    lwc2  C2_VXY0,0($4)
    lwc2  C2_VZ0,4($4)
    lwc2  C2_VXY1,0($3)
    lwc2  C2_VZ1,4($3)
    lwc2  C2_VXY2,0($2)
    lwc2  C2_VZ2,4($2)
    nop
    nop
    cop2  GTE_RTPT
    lw    $2,-12($9)
    nop
    sw    $2,0($8)
    lbu   $2,-13($9)
    nop
    ori   $2,$2,0x10
    sb    $2,3($8)
    cfc2  $12,C2_FLAG
    nop
    sw    $12,0($24)
    lw    $2,36($8)
    nop
    and   $2,$2,$16
    bne   $2,$0,.Lnext
    nop
    nop
    nop
    cop2  GTE_NCLIP
    swc2  C2_MAC0,0($14)
    lw    $2,24($8)
    nop
    blez  $2,.Lnext
    nop
    swc2  C2_SXY0,8($7)
    swc2  C2_SXY1,16($7)
    swc2  C2_SXY2,24($7)
    nop
    nop
    cop2  GTE_AVSZ3
    swc2  C2_OTZ,0($14)
    lwc2  C2_RGB,0($8)
    lhu   $2,0($9)
    nop
    sll   $2,$2,3
    addu  $2,$6,$2
    lwc2  C2_VXY0,0($2)
    lwc2  C2_VZ0,4($2)
    nop
    nop
    cop2  GTE_NCDS
    lw    $3,24($8)
    lw    $2,12($8)
    nop
    srav  $3,$3,$2
    lw    $2,16($8)
    sll   $3,$3,2
    addu  $2,$2,$3
    sw    $2,52($8)
    addiu $2,$7,4
    swc2  C2_RGB2,0($2)
    addiu $2,$10,8
    lwc2  C2_RGB,0($2)
    lhu   $2,0($9)
    nop
    sll   $2,$2,3
    addu  $2,$6,$2
    lwc2  C2_VXY0,0($2)
    lwc2  C2_VZ0,4($2)
    nop
    nop
    cop2  GTE_NCDS
    lw    $2,52($8)
    nop
    lw    $2,0($2)
    nop
    and   $2,$2,$13
    or    $2,$2,$25
    sw    $2,0($7)
    addiu $2,$7,12
    swc2  C2_RGB2,0($2)
    addiu $2,$10,12
    lwc2  C2_RGB,0($2)
    lhu   $2,0($9)
    nop
    sll   $2,$2,3
    addu  $2,$6,$2
    lwc2  C2_VXY0,0($2)
    lwc2  C2_VZ0,4($2)
    nop
    nop
    cop2  GTE_NCDS
    lw    $3,52($8)
    and   $2,$7,$13
    sw    $2,0($3)
    addiu $2,$7,20
    swc2  C2_RGB2,0($2)
    addiu $7,$7,28
.Lnext:
    addiu $11,$11,1
    addiu $9,$9,24
    slt   $2,$11,$15
    bne   $2,$0,.Ltriangle
    addiu $10,$10,24
.Ldone:
    addu  $2,$7,$0
    lw    $16,0($29)
    jr    $31
    addiu $29,$29,8
    nop
    nop
    nop
