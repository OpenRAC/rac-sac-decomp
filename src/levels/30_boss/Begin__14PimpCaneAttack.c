/* Begin__14PimpCaneAttack -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the cane animation and resets the attack to two shots.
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

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void PlayAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
}

void Begin__14PimpCaneAttack(PimpCaneAttack *self)
{
    CaneAttackContext *context = self->machine->context;
    Moby *moby = self->machine->moby;

    PlayAnim(moby, 13);
    context->shots = 2;
    context->flameWall = 0;
    context->unk_0C = 0;
}
