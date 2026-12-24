/* Update__17HenchbotJackDeathf -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the launch that throws the dying henchbot away; once it has landed the
 * henchbot is scaled to its final size, explodes and is destroyed.
 */

typedef struct LaunchAnims {
    unsigned char start;                    /* 0x00 */
    unsigned char loop;                     /* 0x01 */
    unsigned char land;                     /* 0x02 */
    unsigned char blend;                    /* 0x03 */
} LaunchAnims;

typedef struct Launch {
    char pad_00[0x20];
} Launch;

typedef struct JackState {
    char pad_00[0x68];
    Launch launch;                          /* 0x68 */
    float deathScale;                       /* 0x88 */
} JackState;

typedef struct MATRIX4 {
    float m[4][4];                          /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[6];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    JackState *state;                       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotJackDeath {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} HenchbotJackDeath;

extern const LaunchAnims D_L11_002C5790;
extern int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(Launch *launch, Moby *moby, float speed, unsigned char *phase, LaunchAnims anims);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void HenchbotShared_Explode__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Update__17HenchbotJackDeathf(HenchbotJackDeath *self, float dt)
{
    Moby *moby = self->machine->moby;
    JackState *state = moby->state;
    LaunchAnims anims = D_L11_002C5790;

    if (Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(&state->launch, moby, 0.4f, &moby->phase, anims)) {
        float scale = state->deathScale;

        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, scale, scale, scale);
        HenchbotShared_Explode__FP4Moby(moby);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
