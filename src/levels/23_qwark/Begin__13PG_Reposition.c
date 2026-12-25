/* Begin__13PG_Reposition -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the reposition state: picks a point 12 units from the target, turned
 * 0.4 radians around it from the owner's present side, sends the navigation
 * there and starts the common go-to-point behaviour. The result of
 * setting the navigation target is not used.
 */

typedef struct {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} __attribute__((aligned(16))) VEC3;

typedef struct Navigate Navigate;

typedef struct {
    char pad_00[0x34];
    unsigned int target;        /* 0x34 */
} EnemyState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_40[0x18];
    EnemyState *state;          /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x08];
    Navigate *navigate;         /* 0x10 */
} PG_Reposition;

extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern float sqrtf(float x);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void Begin__20BasicNavigateToPoint(PG_Reposition *self);

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.53674316e-07f)) {
        scale = sqrtf(scale);
        scale = length / scale;
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void Begin__13PG_Reposition(PG_Reposition *self)
{
    Moby *moby = self->machine->moby;
    EnemyState *state = moby->state;
    VEC3 offset;
    VEC3 pos;
    VEC3 *target;

    target = ENEMYTARGET_GetTargetPos__FUi(state->target);
    offset.x = moby->pos.x - target->x;
    offset.z = moby->pos.z - target->z;
    offset.y = 0.0f;
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&offset, &offset, 0.4f);
    SetLengthXZ(&offset, 12.0f);
    target = ENEMYTARGET_GetTargetPos__FUi(state->target);
    pos.x = target->x + offset.x;
    pos.z = target->z + offset.z;
    pos.y = moby->pos.y;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
    Begin__20BasicNavigateToPoint(self);
}
