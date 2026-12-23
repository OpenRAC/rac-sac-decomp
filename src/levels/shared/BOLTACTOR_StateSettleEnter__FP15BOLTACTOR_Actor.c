/* BOLTACTOR_StateSettleEnter__FP15BOLTACTOR_Actor -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the settle state: copies the bouncer from the body and stores the
 * horizontal velocity as a unit direction, or a fixed direction when it is
 * almost zero.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_151C70.c.
 */

typedef struct S {
    char pad0[0x14];
    short f14;
    char pad16[0x1A];
    float f30;
    char pad34[4];
    float f38;
    char pad3C[0x24];
    float v60[4];
    char pad70[0xC];
    float f7C;
    float f80;
    float f84;
} S;
extern void BALLPHYSICS_BouncerFromBody__FP19BALLPHYSICS_BouncerPC16BALLPHYSICS_Body(float *a, float *b);
extern float sqrtf(float x);

void BOLTACTOR_StateSettleEnter__FP15BOLTACTOR_Actor(S *p)
{
    float y, x, d, inv;
    p->f14 = 1;
    BALLPHYSICS_BouncerFromBody__FP19BALLPHYSICS_BouncerPC16BALLPHYSICS_Body(p->v60, p->v60);
    x = p->f30;
    y = p->f38;
    d = x * x + y * y;
    if (d < 9.5367431640625e-07f) {
        p->f7C = 0;
        p->f80 = 1.0f;
    } else {
        inv = 1.0f / sqrtf(d);
        p->f7C = x * inv;
        p->f80 = y * inv;
    }
    p->f84 = 0;
}
