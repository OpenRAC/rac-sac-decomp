/* Begin__19StaticMidge_Respawn -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the midge at its respawn point, restores its health, clears its status
 * and its recoil.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    struct MobyAnim *anim;                  /* 0x48 */
    char pad_4C[8];
    struct StaticMidgeParams *params;      /* 0x54 */
    struct StaticMidgeState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct StaticMidgeParams {
    char pad_00[0x54];
    float respawnDelay;                     /* 0x54 */
    const Moby *respawnPoint;               /* 0x58 */
} StaticMidgeParams;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct HorizontalVector {
    float x, z;
} HorizontalVector;

typedef struct Recoil {
    float field_00;                         /* 0x00 */
    float field_04;                         /* 0x04 */
    HorizontalVector direction;             /* 0x08 */
    float field_10;                         /* 0x10 */
} Recoil;

typedef struct StaticMidgeState {
    float health;                           /* 0x00 */
    const VMethod *vtable;                  /* 0x04 */
    char pad_08[0x18];
    Recoil recoil;                          /* 0x20 */
} StaticMidgeState;

static __inline__ void ChangeStatus(StaticMidgeState *state, int mask, int value)
{
    state->vtable[2].func((char *)state + state->vtable[2].delta, mask, value);
}

typedef struct RespawnData {
    VEC3 target;                            /* 0x00 */
    float turnSpeed;                        /* 0x0C */
    float turnAngle;                        /* 0x10 */
    unsigned int substate;                  /* 0x14 */
    float delay;                            /* 0x18 */
    unsigned char node;                     /* 0x1C */
} RespawnData;

typedef struct StateMachine {
    char pad_00[0xC];
    struct RespawnData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct StaticMidge_Respawn {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} StaticMidge_Respawn;

extern int G_levelId;
extern VEC3 g_zeroVec3;
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);

static __inline__ void CopyMatrix(Moby *out, const Moby *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetHorizontal(HorizontalVector *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void ResetRecoil(Recoil *self)
{
    self->field_10 = 0.0f;
    SetHorizontal(&self->direction, &g_zeroVec3);
    self->field_00 = 0.0f;
    self->field_04 = 0.0f;
}

void Begin__19StaticMidge_Respawn(StaticMidge_Respawn *self)
{
    Moby *moby = self->machine->moby;
    RespawnData *data = self->machine->data;
    StaticMidgeState *state = moby->state;
    StaticMidgeParams *params = moby->params;

    data->substate = 0;
    moby->flags |= 0x20;
    CopyMatrix(moby, params->respawnPoint);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
    data->delay = params->respawnDelay;
    data->node = 0;
    CopyPosition(&data->target, &moby->pos);
    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xF29C4C65, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    ChangeStatus(state, -1, 8);
    ResetRecoil(&state->recoil);
    moby->flags &= ~0x10;
}
