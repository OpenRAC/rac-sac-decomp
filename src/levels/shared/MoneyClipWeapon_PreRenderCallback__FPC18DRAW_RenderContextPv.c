/* MoneyClipWeapon_PreRenderCallback__FPC18DRAW_RenderContextPv -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pre-render hook for the money clip weapon: when the object's flag bit is set
 * and its record has a destination matrix, copies the object's 4x4 matrix into
 * that destination (rows 2 first, then 0, 1 and 3).
 *
 * Adapted from LEVEL_08:0x1CA418 (rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA418.c).
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct M {
    float f[16];
} M;

typedef struct ObjRec {
    char pad_00[4];
    M *dst;                 /* 0x04 */
} ObjRec;

typedef struct Obj {
    M m;                    /* 0x00 */
    char pad_40[0x58 - 0x40];
    ObjRec *rec;            /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;     /* 0x64 */
} Obj;

void MoneyClipWeapon_PreRenderCallback__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *ctx, void *obj_v)
{
    Obj *self;
    ObjRec *rec;
    M *dst;

    self = (Obj *)obj_v;
    rec = self->rec;
    if (self->flags & 1) {
        dst = rec->dst;
        if (dst != 0) {
            dst->f[8] = self->m.f[8];
            dst->f[9] = self->m.f[9];
            dst->f[10] = self->m.f[10];
            dst->f[11] = self->m.f[11];
            dst->f[0] = self->m.f[0];
            dst->f[1] = self->m.f[1];
            dst->f[2] = self->m.f[2];
            dst->f[3] = self->m.f[3];
            dst->f[4] = self->m.f[4];
            dst->f[5] = self->m.f[5];
            dst->f[6] = self->m.f[6];
            dst->f[7] = self->m.f[7];
            dst->f[12] = self->m.f[12];
            dst->f[13] = self->m.f[13];
            dst->f[14] = self->m.f[14];
            dst->f[15] = self->m.f[15];
        }
    }
}
