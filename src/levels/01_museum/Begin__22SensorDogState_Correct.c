/* Begin__22SensorDogState_Correct -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the leap with which the sensor dog corrects its position.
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

void Begin__22SensorDogState_Correct(SensorDogState *self)
{
    Moby *moby = self->context->moby;
    SensorDogVars *vars = moby->state;

    moby->phase = 11;
    AnimTranslator_Start__FP14AnimTranslatorb(&vars->translator, 1);
    vars->anim = 15;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anim, 0.125f, 0, 1, 0.0f);
}
