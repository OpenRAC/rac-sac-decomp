/* GRINDRAIL_TestEnterState__FP7RATCHET -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the grind rail controllers for the first rail within reach of the
 * ratchet and, if its sphere-versus-box test passes, latches the rail into
 * the ratchet state. Optionally draws the rail boxes for debugging.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_056BD0.c.
 */

typedef struct GrindEnt {
    unsigned char pad_00[0xC];
    float a[3];                 /* 0x0C */
    float b[3];                 /* 0x18 */
    float pos[3];               /* 0x24 */
    int w_30;                   /* 0x30 */
} GrindEnt;

typedef struct RATCHET {
    unsigned char pad_00[0x30];
    float pos[3];               /* 0x30 */
    unsigned char pad_3C[0xAB4 - 0x3C];
    short state_AB4;            /* 0xAB4 */
    short state_AB6;            /* 0xAB6 */
    unsigned char pad_AB8[0xD18 - 0xAB8];
    int field_D18;              /* 0xD18 */
} RATCHET;

extern int RATCHET_IsDying__FPC7RATCHET(const RATCHET *self);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(const float *p, float r, const float *c, const float *e, const float *ax, const float *ay, const float *az, float s);
extern void DEBUGDRAW_DrawBox__FPC8MATRIX43PC4VEC3Ui(const void *m, const void *v, unsigned int color);

extern int g_grindrail_controllerCount;
extern GrindEnt *g_grindrail_controllers;
extern unsigned char g_grindrail_draw_rail;
extern unsigned char D_L03_00296A26;
extern unsigned char D_L03_002D8B68[];
extern float D_L03_003DDDD0;

int GRINDRAIL_TestEnterState__FP7RATCHET(RATCHET *self)
{
    GrindEnt *e;
    GrindEnt *end;
    float r2;
    float px;
    float py;
    float pz;
    float dx;
    float dy;
    float dz;

    if (self->state_AB4 == 0x30 || RATCHET_IsDying__FPC7RATCHET(self)) {
        return 0;
    }

    e = g_grindrail_controllers;
    end = e + g_grindrail_controllerCount;
    r2 = D_L03_003DDDD0 * D_L03_003DDDD0;
    px = self->pos[0];
    py = self->pos[1];
    pz = self->pos[2];
    for (; e != end; e++) {
        if (g_grindrail_draw_rail != 0 || D_L03_00296A26 != 0) {
            DEBUGDRAW_DrawBox__FPC8MATRIX43PC4VEC3Ui(e, D_L03_002D8B68, 0xFF00FF00);
        }
        dx = e->pos[0] - px;
        dy = e->pos[1] - py;
        dz = e->pos[2] - pz;
        if (dx * dx + dy * dy + dz * dz < r2) {
            if ((unsigned char)TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(self->pos, r2, e->pos, (float *)D_L03_002D8B68, (float *)e, e->a, e->b, 1.0f)) {
                break;
            }
        }
    }
    if (e == end) {
        return 0;
    }
    self->state_AB6 = 0x30;
    self->field_D18 = e->w_30;
    return 0;
}
