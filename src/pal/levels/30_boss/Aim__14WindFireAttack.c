/* Aim__14WindFireAttack -- 312 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Predicts where the player will be, turns the direction towards that place by the
 * angle chosen for the next shot and makes the boss's upper body follow it.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Predictor {
    char pad_00[0x3C];
} Predictor;

typedef struct PredictorConstraints PredictorConstraints;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

typedef struct PLAYER {
    char pad_000[0x2FC];
    Predictor predictor;            /* 0x2FC */
    char pad_338[0x778];
    const PredictorConstraints *constraints; /* 0xAB0 */
} PLAYER;

typedef struct FinalBossMovement {
    VEC2 upperDir;                  /* 0x00 */
} FinalBossMovement;

typedef struct BossState {
    char pad_00[0x5C];
    FinalBossMovement movement;     /* 0x5C */
} BossState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    BossState *state;               /* 0x58 */
} Moby;

typedef struct FlameSlot {
    Moby *wall;                     /* 0x00 */
    float time;                     /* 0x04 */
} FlameSlot;

typedef struct WindFireData {
    int frame;                      /* 0x000 */
    int time;                       /* 0x004 */
    const VEC3 *center;             /* 0x008 */
    unsigned char firing;           /* 0x00C */
    FlameSlot slots[10];            /* 0x010 */
    int field_60;                   /* 0x060 */
    int nextSlot;                   /* 0x064 */
    VEC2 turn;                      /* 0x068 */
    char vortex[0x2F4];             /* 0x070 */
    int field_364;                  /* 0x364 */
} WindFireData;

typedef struct StateContext {
    char pad_00[0xC];
    WindFireData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct WindFireAttack {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} WindFireAttack;

extern PLAYER *g_pActivePlayer;
extern const FinalBossMovementConfig D_L30_0025D9C0;

extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const Predictor *predictor, VEC2 *out, unsigned int frames, const PredictorConstraints *constraints);
extern void FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(FinalBossMovement *movement, Moby *moby, const VEC2 *dir, const FinalBossMovementConfig *config);
extern float sqrtf(float x);

static __inline__ void Set(VEC2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static __inline__ float Normalize(VEC2 *out, const VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float length;

    if (scale < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

static __inline__ void Rotate(VEC2 *out, const VEC2 *in, float sine, float cosine)
{
    Set(out, in->x * cosine + in->y * sine, in->y * cosine - in->x * sine);
}

void Aim__14WindFireAttack(WindFireAttack *self)
{
    WindFireData *data = self->context->data;
    Moby *moby = self->context->moby;
    BossState *state = moby->state;
    PLAYER *player = g_pActivePlayer;
    VEC2 target;
    VEC2 dir;

    Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(&player->predictor, &target, data->frame + 37, player->constraints);
    dir.x = target.x - moby->pos.x;
    dir.y = target.y - moby->pos.z;
    Normalize(&dir, &dir);
    Rotate(&dir, &dir, data->turn.x, data->turn.y);
    FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(&state->movement, moby, &dir, &D_L30_0025D9C0);
}
