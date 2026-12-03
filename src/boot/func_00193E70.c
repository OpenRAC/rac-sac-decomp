/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00129990.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

/* cflags: -G0 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Ent;

extern Ent *D_0028FDA4;
extern Ent *D_0028FDAC;

void func_00193E70(s32 i) {
    if (i < 0) {
        D_0028FDA4[i & 0x7FFFFFFF].f0 = 0;
    } else {
        D_0028FDAC[i].f0 = 0;
    }
}
