/* Update__14HenchbotLaunchf -- 592 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the henchbot up out of sight, waits, puts it above a random point of the
 * arena, turned along the line from the Jack of All Trades to it, and drops it to
 * the floor, where the next state follows.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct ApeObj {
    char pad_00[0x10];
    float animSpeed;                        /* 0x10 */
} ApeObj;

typedef struct JackState {
    char pad_00[0x20];
    float landX;                            /* 0x20 */
    float landZ;                            /* 0x24 */
    char pad_28[0x34];
    VEC3 velocity;                          /* 0x5C */
    char pad_68[0x1C];
    float turnSpeed;                        /* 0x84 */
    char pad_88[0xAC];
    char landState[4];                      /* 0x134 */
} JackState;

typedef struct Moby {
    VEC4 up;                                /* 0x00 */
    VEC4 left;                              /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    ApeObj *object;                         /* 0x48 */
    char pad_4C[0xC];
    JackState *state;                       /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct LaunchData {
    int step;                               /* 0x00 */
    void *nextState;                        /* 0x04 */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *data;                       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotLaunch {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} HenchbotLaunch;

typedef struct MobyRef {
    Moby *moby;                             /* 0x00 */
} MobyRef;

extern MobyRef D_L11_00284954;
extern float sqrtf(float x);
extern void HenchbotJack_UpdateRotation__FP4Mobyf(Moby *moby, float speed);
extern void JackOfAllTrades_RandomPointInArena__FP4MobyP4VEC3(Moby *moby, VEC3 *point);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void NormalizeXZ(VEC3 *v)
{
    float scale;

    scale = 1.0f / sqrtf(v->x * v->x + v->z * v->z);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

void Update__14HenchbotLaunchf(HenchbotLaunch *self, float dt)
{
    LaunchData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    JackState *state = moby->state;

    if (data->step == 0) {
        HenchbotJack_UpdateRotation__FP4Mobyf(moby, state->turnSpeed);
        AddTo((VEC3 *)&moby->pos, &state->velocity);
        if (moby->pos.y >= 20.0f) {
            VEC3 point;

            data->step = 1;
            moby->timer = 25.0f;
            moby->flags |= 0x20;
            JackOfAllTrades_RandomPointInArena__FP4MobyP4VEC3(D_L11_00284954.moby, &point);
            state->landX = point.x;
            state->landZ = point.z;
        }
    } else if (data->step == 1) {
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            VEC3 *pos = (VEC3 *)&moby->pos;
            VEC3 *forward = (VEC3 *)&moby->forward;
            Moby *jack;

            moby->flags &= ~0x20;
            data->step = 2;
            pos->x = state->landX;
            pos->z = state->landZ;
            moby->pos.y = 20.0f;
            jack = D_L11_00284954.moby;
            forward->x = pos->x - jack->pos.x;
            forward->z = pos->z - jack->pos.z;
            NormalizeXZ(forward);
            moby->forward.y = 0.0f;
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&moby->up, (VEC3 *)&moby->left, forward);
        }
    } else if (data->step == 2) {
        moby->pos.y -= 20.0f * (1.0f / 25.0f);
        if (moby->pos.y <= 0.0f) {
            moby->pos.y = 0.0f;
            data->nextState = state->landState;
            moby->object->animSpeed = 1.0f;
        }
    }
    MOBY_Moved__FP4Moby(moby);
}
