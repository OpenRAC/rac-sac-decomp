/* Enter__14GCP_MeleeStateP16GiantClankPlayer -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entering the melee state: activates a machine state, selects the
 * three-step combo, loads the movement parameters and starts the first attack.
 * The duration of the animation is asked for and not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MoveParams {
    int w[7];
} MoveParams;

typedef struct State {
    int unk_00[3];
} State;

typedef struct StateMachine {
    State *first;       /* 0x00 */
    State *current;     /* 0x04 */
    int unk_08[3];
} StateMachine;

typedef struct Moby Moby;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} AnimState;

struct Moby {
    char pad_00[0x20];
    VEC3 facing;            /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0xC];
    AnimState *animState;   /* 0x48 */
};

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x90C];
    MoveParams move;                /* 0xB70 */
    char pad_B8C[0x3C];
    StateMachine machine;           /* 0xBC8 */
    State state_BDC;                /* 0xBDC */
} GiantClankPlayer;

typedef struct TargetConfig {
    int unk_00[4];
} TargetConfig;

typedef struct ComboStep {
    int attack;             /* 0x00 */
    float distance;         /* 0x04 */
    TargetConfig target;    /* 0x08 */
} ComboStep;

typedef struct MeleeAttack {
    int anim;               /* 0x00 */
    float lungeStart;       /* 0x04 */
    float lungeEnd;         /* 0x08 */
    float steerEnd;         /* 0x0C */
    int unk_10[2];
    float cancelTime;       /* 0x18 */
    int unk_1C[2];
    float blendStart;       /* 0x24 */
    float animSpeed;        /* 0x28 */
    int unk_2C[2];
} MeleeAttack;

typedef struct MeleeState {
    int unk_00;
    ComboStep *combo;       /* 0x04 */
    Moby *target;           /* 0x08 */
    int comboLength;        /* 0x0C */
    int step;               /* 0x10 */
    unsigned char queued;   /* 0x14 */
    float speed;            /* 0x18 */
    float acceleration;     /* 0x1C */
    float lungeStart;       /* 0x20 */
    float lungeEnd;         /* 0x24 */
} MeleeState;

extern MeleeAttack D_L05_00238238[];
extern ComboStep D_L05_002382D8[];
extern MoveParams D_L05_00238320;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern float GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(GiantClankPlayer *player, int anim);
extern void GCP_ClearHitMoby__FP16GiantClankPlayer(GiantClankPlayer *player);
extern Moby *Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(GiantClankPlayer *player, const TargetConfig *config);

static __inline__ void StartAttack(MeleeState *self, GiantClankPlayer *player, int step)
{
    const MeleeAttack *attack;
    float start;
    float end;
    float distance;
    float duration;
    float rate;
    float speed;

    self->step = step;
    attack = &D_L05_00238238[self->combo[step].attack];
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, attack->anim, attack->blendStart, 0.15f);
    player->moby->animState->speed = attack->animSpeed;
    GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(player, attack->anim);
    start = attack->lungeStart;
    self->lungeStart = start;
    end = attack->lungeEnd;
    self->lungeEnd = end;
    distance = self->combo[step].distance;
    duration = end - start;
    rate = 1.0f / duration;
    self->queued = 0;
    speed = 2.0f * distance * rate;
    self->speed = speed * (1.0f / 25.0f);
    self->acceleration = -speed * rate * (1.0f / 25.0f) * (1.0f / 25.0f);
    GCP_ClearHitMoby__FP16GiantClankPlayer(player);
    self->target = Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(player, &self->combo->target);
}

void Enter__14GCP_MeleeStateP16GiantClankPlayer(MeleeState *self, GiantClankPlayer *player)
{
    SetActiveState__12StateMachineP5State(&player->machine, &player->state_BDC);
    self->combo = D_L05_002382D8;
    self->comboLength = 3;
    player->move = D_L05_00238320;
    StartAttack(self, player, 0);
}
