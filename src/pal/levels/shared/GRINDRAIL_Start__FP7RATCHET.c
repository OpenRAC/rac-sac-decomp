/* GRINDRAIL_Start__FP7RATCHET -- 288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a grind rail: finds the rail (testing for an entry first if the
 * ratchet has none), sets up the ratchet's grind state, starts the grind
 * animation and enters the rail's first state.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_057D00.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct GrindRail {
    char pad_00[0x54];
    void *child;                /* 0x54 */
} GrindRail;

typedef struct RATCHET {
    char pad_000[0x30];
    Vec3 pos;                   /* 0x30 */
    char pad_03C[0xDC];
    float f_118;                /* 0x118 */
    float f_11C;                /* 0x11C */
    float f_120;                /* 0x120 */
    char pad_124[0x13C];
    void *moby;                 /* 0x260 */
    char pad_264[0x158];
    int w_3BC;                  /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short s_ABA;       /* 0xABA */
    char pad_ABC[0x22C];
    int w_CE8;                  /* 0xCE8 */
    char pad_CEC[0x10];
    int w_CFC;                  /* 0xCFC */
    float f_D00;
    float f_D04;
    float f_D08;
    float f_D0C;
    float f_D10;
    float f_D14;
    GrindRail *grind;           /* 0xD18 */
    Vec3 tgt;                   /* 0xD1C */
    float f_D28;
    float f_D2C;
    char pad_D30[8];
    int w_D38;                  /* 0xD38 */
    int w_D3C;                  /* 0xD3C */
    char pad_D40[4];
    float f_D44;                /* 0xD44 */
    char pad_D48[4];
    float f_D4C;
    float f_D50;
    char pad_D54[4];
    int w_D58;                  /* 0xD58 */
    int w_D5C;                  /* 0xD5C */
    int w_D60;                  /* 0xD60 */
} RATCHET;

extern GrindRail *GRINDRAIL_TestEnterState__FP7RATCHET(RATCHET *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float blend, int a, int b, float c);
extern void func_L03_135450(RATCHET *self, void *child);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int ctx);

void GRINDRAIL_Start__FP7RATCHET(RATCHET *self)
{
    GrindRail *rail;
    void *child;
    Vec3 *src;
    Vec3 *dst;

    rail = self->grind;
    if (rail == 0) {
        rail = GRINDRAIL_TestEnterState__FP7RATCHET(self);
        if (rail == 0) {
            return;
        }
    }
    child = rail->child;
    self->w_CE8 = 0;
    self->s_ABA = 1;
    self->w_D38 = 1;
    self->w_3BC = 0x42;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x42, 0.4f, 0, 1, 0.0f);
    src = &self->pos;
    dst = &self->tgt;
    self->w_D3C = -1;
    self->f_D44 = 50.0f;
    dst->x = src->x;
    self->w_CFC = 0;
    self->f_D00 = 0.0f;
    self->f_D04 = 0.0f;
    self->f_D08 = 0.0f;
    self->f_D2C = 0.0f;
    self->f_D28 = 0.0f;
    self->f_D4C = 0.0f;
    self->f_D50 = 0.0f;
    dst->y = src->y;
    dst->z = src->z;
    self->f_D14 = 0.0f;
    self->f_D10 = 0.0f;
    self->f_D0C = 0.0f;
    self->f_120 = 0.0f;
    self->f_11C = 0.0f;
    self->f_118 = 0.0f;
    self->w_D5C = 0;
    self->w_D60 = 0;
    self->w_D58 = 0;
    func_L03_135450(self, child);
    CONTROLLER_SetActiveContext__FUi(8);
}
