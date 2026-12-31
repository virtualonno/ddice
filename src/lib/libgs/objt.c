#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <stdio.h>

struct TmdPrimitiveHeader {
    u_short runLength;
    u_char flags;
    u_char mode;
};

typedef union TmdPrimitiveWord {
    u_long word;
    struct TmdPrimitiveHeader header;
} TmdPrimitiveWord;

typedef struct TmdObject {
    SVECTOR *vertices;
    u_long vertexCount;
    SVECTOR *normals;
    u_long normalCount;
    TmdPrimitiveWord *primitives;
    u_long primitiveCount;
    long scale;
} TmdObject;

void GsLinkObject4(u_long base, GsDOBJ2 *obj, int index)
{
    static const char diagnostic[] = "GPU CODE %02xH not assigned.\n";
    /* Indexed by GPU mode 0x20 through 0x3d, ignoring semitransparency. */
    static void *const dispatch[] = {
        &&flatTriangle,    &&fourWords,     &&badMode, &&badMode, /* 20-23 */
        &&sixWords,        &&sevenWords,    &&badMode, &&badMode, /* 24-27 */
        &&flatQuad,        &&fourWords,     &&badMode, &&badMode, /* 28-2b */
        &&eightWords,      &&eightWords,    &&badMode, &&badMode, /* 2c-2f */
        &&gouraudTriangle, &&sixWords,      &&badMode, &&badMode, /* 30-33 */
        &&sevenWords,      &&nineWords,     &&badMode, &&badMode, /* 34-37 */
        &&gouraudQuad,     &&sevenWords,    &&badMode, &&badMode, /* 38-3b */
        &&nineWords,       &&elevenWords,                         /* 3c-3d */
    };
    u_char mode = 0;
    u_char flags = 0;
    u_long i = 0;
    u_long runLength = 0;
    TmdObject *tmd = &((TmdObject *)base)[index];
    TmdPrimitiveWord *primitive, *run;
    u_long count;

    obj->tmd = (u_long *)tmd;
    primitive = tmd->primitives;
    count = tmd->primitiveCount;
    run = primitive;
    if (i < count) {
        void *const *table = dispatch;
        do {
            u_char previousMode = mode;
            u_char previousFlags = flags;
            unsigned int opcode;
            u_long header = primitive->word;

            mode = header >> 24;
            flags = header >> 16;
            if (previousMode && (mode != previousMode || flags != previousFlags)) {
                run->header.runLength = runLength;
                runLength = 0;
                run = primitive;
            }
            opcode = (mode & 0xfd) - 0x20;
            if (opcode >= sizeof(dispatch) / sizeof(dispatch[0]))
                goto badMode;
            goto *table[opcode];

        flatTriangle:
            if (!(flags & 4))
                goto fourWords;
        sixWords:
            primitive += 6;
            goto nextPrimitive;
        gouraudTriangle:
            if (!(flags & 4))
                goto fiveWords;
        sevenWords:
            primitive += 7;
            goto nextPrimitive;
        flatQuad:
            if (!(flags & 4))
                goto fiveWords;
        eightWords:
            primitive += 8;
            goto nextPrimitive;
        fiveWords:
            primitive += 5;
            goto nextPrimitive;
        fourWords:
            primitive += 4;
            goto nextPrimitive;
        elevenWords:
            primitive += 11;
            goto nextPrimitive;
        gouraudQuad:
            if (!(flags & 4))
                goto sixWords;
        nineWords:
            primitive += 9;
            goto nextPrimitive;
        badMode:
            printf(diagnostic, mode);
        nextPrimitive:
            i++;
            runLength++;
        } while (i < count);
    }
    run->header.runLength = runLength;
}
