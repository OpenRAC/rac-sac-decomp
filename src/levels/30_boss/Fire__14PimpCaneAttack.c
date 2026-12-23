/* Fire__14PimpCaneAttack -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a flame wall two units in front of the boss and uses up one shot.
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

extern int FlameWall_Create__FPC4VEC3T0b(const VEC3 *pos, const VEC3 *dir, int flag);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Fire__14PimpCaneAttack(PimpCaneAttack *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    BossState *state = moby->state;
    CaneAttackContext *context;
    VEC3 dir;
    VEC3 pos;

    dir.x = state->movement.dirX;
    dir.z = state->movement.dirZ;
    dir.y = 0.0f;
    Copy(&pos, &moby->pos);
    pos.x += dir.x * 2.0f;
    pos.z += dir.z * 2.0f;
    context = machine->context;
    context->flameWall = FlameWall_Create__FPC4VEC3T0b(&pos, &dir, 0);
    context->shots--;
}
