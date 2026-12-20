/* CAMDEBUG_Init__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_011D00.c (commit 3470a58cb).
 */

typedef struct Vec4 { float x; float y; float z; float w; } Vec4;
extern Vec4 D_L01_0031A640;
extern float D_L01_0031A604;
extern float D_L01_0031A608;

void CAMDEBUG_Init__Fv(void)
{
    Vec4 *v = &D_L01_0031A640;
    float zero = 0.0f;

    v->x = zero;
    v->y = 2.0f;
    v->z = 7.0f;
    v->w = 1.0f;
    D_L01_0031A604 = zero;
    D_L01_0031A608 = zero;
}
