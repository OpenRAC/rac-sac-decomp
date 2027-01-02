/* Update__14PimpCaneAttackf -- 680 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims and fires during the cane animation, then turns the boss towards its
 * movement direction until the delay before the next shot has passed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct FinalBossMovement {
    float dirX; /* 0x00 */
    float dirZ; /* 0x04 */
} FinalBossMovement;

typedef struct BossState {
    char pad_00[0x58];
    int anim;                   /* 0x58 */
    FinalBossMovement movement; /* 0x5C */
} BossState;

typedef struct AnimSub {
    char pad_00[0x10];
    float speed; /* 0x10 */
} AnimSub;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward; /* 0x20 */
    char pad_2C[4];
    VEC3 pos; /* 0x30 */
    char pad_3C[0xC];
    AnimSub *sub; /* 0x48 */
    char pad_4C[0xC];
    BossState *state; /* 0x58 */
} Moby;

typedef struct CaneAttackContext {
    int delay;     /* 0x00 */
    int shots;     /* 0x04 */
    int flameWall; /* 0x08 */
    int unk_0C;    /* 0x0C */
} CaneAttackContext;

typedef struct StateMachine {
    char pad_00[0xC];
    CaneAttackContext *context; /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct PimpCaneAttack {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} PimpCaneAttack;

typedef struct FinalBossMovementConfig FinalBossMovementConfig;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int LEVEL_GetDifficulty__Fv(void);
extern void Aim__14PimpCaneAttack(PimpCaneAttack *self);
extern void Fire__14PimpCaneAttack(PimpCaneAttack *self);
extern void FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(
    FinalBossMovement *movement, Moby *moby, const FinalBossMovementConfig *config);
extern const FinalBossMovementConfig D_L30_0025D9C0;

static __inline__ void PlayAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
}

static __inline__ float FacingDot(const FinalBossMovement *movement, const Moby *moby)
{
    return movement->dirX * moby->forward.x + movement->dirZ * moby->forward.z;
}

void Update__14PimpCaneAttackf(PimpCaneAttack *self, float dt)
{
    Moby *moby = self->machine->moby;
    CaneAttackContext *context = self->machine->context;
    BossState *state = moby->state;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (state->anim == 13) {
        if (time < 1.0f / 3.0f) {
            Aim__14PimpCaneAttack(self);
        } else if (time - moby->sub->speed * dt < 1.0f / 3.0f) {
            Fire__14PimpCaneAttack(self);
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (FacingDot(&state->movement, moby) < 0.70710677f) {
                PlayAnim(moby, 11);
            } else {
                PlayAnim(moby, 14);
            }
            context->delay = LEVEL_GetDifficulty__Fv() * 6.0f + 6.0f;
            context->flameWall = 0;
            context->unk_0C = 0;
        }
    } else {
        Aim__14PimpCaneAttack(self);
        if (--context->delay <= 0 && context->shots > 0) {
            PlayAnim(moby, 13);
            moby->sub->speed = 2.0f;
        } else if (state->anim == 11) {
            FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(
                &state->movement, moby, &D_L30_0025D9C0);
        } else if (FacingDot(&state->movement, moby) < 0.70710677f) {
            PlayAnim(moby, 11);
            FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(
                &state->movement, moby, &D_L30_0025D9C0);
        }
    }
}
