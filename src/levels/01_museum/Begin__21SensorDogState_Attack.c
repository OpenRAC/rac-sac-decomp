/* Begin__21SensorDogState_Attack -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the opening animation of the sensor dog's attack from its phase: a jump
 * moves it, a pause set by the difficulty may come first, otherwise it bites.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active;                   /* 0x60 */
} AnimTranslator;

typedef struct SensorDogVars {
    char pad_00[0x14];
    unsigned int anim;                      /* 0x14 */
    char pad_18[0x4];
    AnimTranslator translator;              /* 0x1C */
    char pad_80[0x60];
    VEC3 facing;                            /* 0xE0 */
} SensorDogVars;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    char pad_2C[0x1A];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    SensorDogVars *state;                   /* 0x58 */
    char pad_5C[0x14];
    float delay;                            /* 0x70 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateContext;

typedef struct SensorDogState {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} SensorDogState;

extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int LEVEL_GetDifficulty__Fv(void);
extern const float D_L01_002ADC38[];

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__21SensorDogState_Attack(SensorDogState *self)
{
    Moby *moby = self->context->moby;
    SensorDogVars *vars = moby->state;

    if (moby->phase == 4) {
        AnimTranslator_Start__FP14AnimTranslatorb(&vars->translator, 1);
        vars->anim = 15;
    } else if (moby->phase == 6) {
        moby->delay = D_L01_002ADC38[LEVEL_GetDifficulty__Fv()];
        if (moby->delay > 0.0f) {
            vars->anim = 5;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anim, 0.125f, 0, 1, 0.0f);
        } else {
            CopyVec3(&vars->facing, &moby->up);
            vars->anim = 0;
            moby->phase = 5;
        }
    } else {
        CopyVec3(&vars->facing, &moby->up);
        vars->anim = 0;
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anim, 0.125f, 0, 1, 0.0f);
}
