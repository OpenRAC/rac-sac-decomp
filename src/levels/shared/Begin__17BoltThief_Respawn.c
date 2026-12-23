/* Begin__17BoltThief_Respawn -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the thief back at its spawn point, hidden and with full health, and starts
 * the delay before it comes out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

/* How the thief moves sideways. */
typedef struct StrafeData {
    VEC2 blend;                     /* 0x00 */
    VEC2 velocity;                  /* 0x08 */
    float speed;                    /* 0x10 */
} StrafeData;

typedef struct BoltThiefState {
    float health;                   /* 0x00 */
    char pad_04[0x40];
    StrafeData strafe;              /* 0x44 */
    char pad_58[0x60];
    int field_B8;                   /* 0xB8 */
    int field_BC;                   /* 0xBC */
    int field_C0;                   /* 0xC0 */
} BoltThiefState;

typedef struct BoltThiefParams {
    char pad_00[0x50];
    float respawnDelay;             /* 0x50 */
    const MATRIX4 *spawnPoint;      /* 0x54 */
} BoltThiefParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    BoltThiefParams *params;        /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct RespawnData {
    VEC3 target;                    /* 0x00 */
    float turnSpeed;                /* 0x0C */
    float turnAngle;                /* 0x10 */
    int substate;                   /* 0x14 */
    float delay;                    /* 0x18 */
    unsigned char segment;          /* 0x1C */
} RespawnData;

typedef struct StateContext {
    char pad_00[0xC];
    RespawnData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BoltThief_Respawn {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BoltThief_Respawn;

extern const VEC3 g_zeroVec3;
extern unsigned int G_levelId;
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void BoltThief_Destroy__FP4MobybT1(Moby *moby, int a, int b);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyGroundVector(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void ResetStrafe(StrafeData *self, const VEC3 *velocity)
{
    self->speed = 0.0f;
    CopyGroundVector(&self->velocity, velocity);
    self->blend.x = 0.0f;
    self->blend.y = 0.0f;
}

void Begin__17BoltThief_Respawn(BoltThief_Respawn *self)
{
    Moby *moby = self->context->moby;
    RespawnData *data = self->context->data;
    BoltThiefParams *params = moby->params;
    BoltThiefState *state = moby->state;

    moby->flags |= 0x20;
    CopyMatrix(&moby->matrix, params->spawnPoint);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.row[3], 0.2f, 0, 1);
    data->segment = 0;
    CopyPosition(&data->target, &moby->matrix.row[3]);
    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    data->substate = 0;
    data->delay = params->respawnDelay;
    state->field_B8 = 0;
    state->field_C0 = 0;
    ResetStrafe(&state->strafe, &g_zeroVec3);
    BoltThief_Destroy__FP4MobybT1(moby, 1, 1);
    moby->flags &= ~0x10;
    state->health = ENEMYSTATS_GetHealth__FUiUib(0x0CAD4AF1, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}
