/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00127DF0.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef int s32;

/* cflags: -G0 */
typedef struct {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
} Ring;

void func_00192068(Ring *r) {
    r->count++;
    r->wr++;
    if (r->wr == (u8 *)r + (r->size + 0x10)) {
        r->wr = (u8 *)r + 0x10;
    }
}
