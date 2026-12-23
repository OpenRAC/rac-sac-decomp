/* GetDesiredState__14PimpCaneAttack -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves for the default follow-up state once every shot is fired and the
 * animation is done, otherwise stays in this state.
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

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern PimpCaneAttack *GetDesiredStateDefault__12StateMachine(StateMachine *self);

PimpCaneAttack *GetDesiredState__14PimpCaneAttack(PimpCaneAttack *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;

    if (machine->context->shots <= 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
