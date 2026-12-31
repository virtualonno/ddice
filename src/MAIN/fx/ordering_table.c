/* Compact the selected ordering table while retaining each tag length. */
#include "dd/player.h"
#include "dd/state.h"

/* Address one tag column in the selected display buffer. */
static inline GsOT_TAG *get_ot_tag(int buffer, int i)
{
    return &ordering_tags[buffer][i];
}

void compact_ordering_table(int buffer)
{
    GsOT_TAG *last = &ordering_tags[buffer][1023];
    int i;
    u_long address;
    for (i = 1023; i > 0; i--) {
        address = get_ot_tag(buffer, i)->p;
        if (address != (u_long)ordering_tables[buffer].org - 0x80000000 + ((i - 1) << 2)) {
            last->p = address;
            last = &ordering_tags[buffer][i - 1];
        }
    }
}

void compact_ordering_table_range(int buffer)
{
    GsOT_TAG *last = &ordering_tags[buffer][1023];
    int i;
    u_long address;
    for (i = ot_first; i > ot_limit; i--) {
        address = get_ot_tag(buffer, i)->p;
        if (address != (u_long)ordering_tables[buffer].org - 0x80000000 + ((i - 1) << 2)) {
            last->p = address;
            last = &ordering_tags[buffer][i - 1];
        }
    }
}

void relink_ordering_table_ends(int buffer)
{
    GsOT_TAG *last = &ordering_tags[buffer][1023];
    GsOT_TAG *tag;
    int i;
    for (i = 1023; i > 0; i--) {
        tag = get_ot_tag(buffer, i);
        if (tag->p != (u_long)ordering_tables[buffer].org - 0x80000000 + ((i - 1) << 2)) {
            last->p = tag->p;
            break;
        }
    }
    last = &ordering_tags[buffer][0];
    for (i = 0; i < 1023; i++) {
        tag = get_ot_tag(buffer, i);
        if (tag->p != (u_long)ordering_tables[buffer].org - 0x80000000 + ((i - 1) << 2)) {
            tag->p = last->p;
            break;
        }
    }
}
