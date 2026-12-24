/* Aim__14PimpCaneAttack -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the upper body of the kingpin to the place where the player will be when the flames reach him.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Predictor {
    VEC2 position;                  /* 0x00 */
    char pad_08[0x34];
} Predictor;

typedef struct PredictorConstraints PredictorConstraints;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

typedef struct FinalBossMovement {
    int unk_00;
} FinalBossMovement;

typedef struct BossState {
    char pad_00[0x5C];
    FinalBossMovement movement;     /* 0x5C */
} BossState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    BossState *state;               /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x2BC];
    Predictor predictor;            /* 0x2FC */
    char pad_338[0x778];
    const PredictorConstraints *constraints; /* 0xAB0 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PimpCaneAttack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} PimpCaneAttack;

extern ActivePlayer g_pActivePlayer;
extern const FinalBossMovementConfig D_L30_0025D9C0;

extern float sqrtf(float x);
extern float FlameWall_GetSpeed__Fv(void);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const Predictor *predictor, VEC2 *out, unsigned int frames, const PredictorConstraints *constraints);
extern void FinalBossMovement_MatchUpperToPos__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(FinalBossMovement *movement, Moby *moby, const VEC2 *pos, const FinalBossMovementConfig *config);

static __inline__ float Distance2D(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

void Aim__14PimpCaneAttack(PimpCaneAttack *self)
{
    Moby *moby = self->machine->moby;
    BossState *state = moby->state;
    float distance = Distance2D(&g_pActivePlayer.player->pos, &moby->pos);
    float speed = FlameWall_GetSpeed__Fv();
    unsigned int frames = (unsigned int)(distance / speed);
    VEC2 target;

    Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(&g_pActivePlayer.player->predictor, &target, frames, g_pActivePlayer.player->constraints);
    FinalBossMovement_MatchUpperToPos__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(&state->movement, moby, &target, &D_L30_0025D9C0);
}
