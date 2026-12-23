/* Begin__10BombLaunch -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the bomb launch: blends to the launch animation and sets the delay for
 * the current play mode.
 */

typedef struct AnimSub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimSub;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct JackState {
    char pad_00[0x120];
    int unk_120;
} JackState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    unsigned char phase;            /* 0x46 */
    AnimSub *sub;                   /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    JackState *state;               /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BombLaunch {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BombLaunch;

extern float D_L11_002C5D70[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int GLOBALVARS_IsInReplayMode__Fv(void);

void Begin__10BombLaunch(BombLaunch *self)
{
    Moby *moby = self->context->moby;

    moby->state->unk_120 = 0x10;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x10, 0.15f, 0, 1, 0.0f);
    moby->phase = 0;
    moby->timer = D_L11_002C5D70[GLOBALVARS_IsInReplayMode__Fv()];
}
