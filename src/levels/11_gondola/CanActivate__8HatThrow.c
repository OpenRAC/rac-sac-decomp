/* CanActivate__8HatThrow -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the hat throw when the target is within the attack range and nothing
 * blocks the line between the throwing point and the player.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Collider {
    char pad_00[0xC];
    unsigned short flags; /* 0x0C */
} Collider;

typedef struct JackState {
    char pad_00[0x8];
    Collider collider; /* 0x08 */
} JackState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;         /* 0x30 */
    char pad_3C[0x1C];
    JackState *state; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;          /* 0x260 */
    char pad_264[0x40];
    unsigned int target; /* 0x2A4 */
} PLAYER;

typedef struct HatAttackConfig {
    float minRange;  /* 0x00 */
    float maxRange;  /* 0x04 */
    float tolerance; /* 0x08 */
} HatAttackConfig;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct HatThrow {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} HatThrow;

extern PLAYER *g_pActivePlayer;
extern VEC3 D_L11_002C5B98;

extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *v);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern HatAttackConfig *JackShared_GetHatAttackConfig__Fv(void);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

static __inline__ float Square(float value)
{
    return value * value;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct BoolResult {
    unsigned char value;
} BoolResult;

static __inline__ int IsShotClear(const VEC3 *from, const VEC3 *to)
{
    unsigned char clear = MobyUtil_IsShotClear__FPC4VEC3T0b(from, to, 0);

    return clear != 0;
}

unsigned char CanActivate__8HatThrow(HatThrow *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->machine->moby;
    JackState *state = moby->state;
    float distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(player->target, &moby->pos);
    BoolResult canThrow;
    VEC3 from;
    VEC3 to;
    HatAttackConfig *config;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from, moby, &D_L11_002C5B98);
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(player->moby, &to, 0, 0);
    config = JackShared_GetHatAttackConfig__Fv();
    canThrow.value = 0;
    if (Square(config->minRange - config->tolerance) < distSq
        && distSq < Square(config->maxRange + config->tolerance)) {
        Collider *collider = &state->collider;

        collider->flags |= 8;
        canThrow.value = IsShotClear(&from, &to);
        collider->flags &= ~8;
    }
    return canThrow.value;
}
