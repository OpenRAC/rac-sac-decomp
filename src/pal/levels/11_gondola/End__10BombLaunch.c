/* End__10BombLaunch -- 164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the bomb launch: schedules the next bomb attack from the settings of the
 * current play mode and restores the animation speed.
 */

typedef struct AnimSub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimSub;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct JackState {
    char pad_00[0x24];
    struct BombLaunch *lastAttack;  /* 0x24 */
    char pad_28[0x44 - 0x28];
    int bombsLeft;                  /* 0x44 */
    int nextAttackFrame;            /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    unsigned char unk_58;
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

typedef struct BombSettings {
    char pad_00[0x8];
    int bombCount;                  /* 0x08 */
    int delay;                      /* 0x0C */
    char pad_10[0x28 - 0x10];
} BombSettings;

extern int D_L11_00284EAC;
extern BombSettings D_L11_002C5C70[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);

void End__10BombLaunch(BombLaunch *self)
{
    Moby *moby = self->context->moby;
    JackState *state = moby->state;
    const BombSettings *settings;

    state->lastAttack = self;
    state->nextAttackFrame = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].delay + D_L11_00284EAC * 25;
    settings = &D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()];
    state->unk_58 = 1;
    state->bombsLeft = settings->bombCount;
    moby->sub->speed = 1.0f;
}
