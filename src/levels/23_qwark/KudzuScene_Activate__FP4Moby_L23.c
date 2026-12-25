/* KudzuScene_Activate__FP4Moby -- 924 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the kudzu scene: puts the first moby of a given type that is in mode 2 back
 * to mode 0, places the player, flags the enemies of the wave and aims the camera.
 * The state pointer of the wave is read again for every enemy that is flagged.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    void *params; /* 0x54 */
    void *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobies; /* 0x0C */
    char pad_10[0x2C];
    unsigned int count; /* 0x3C */
} MobyType;

typedef struct EnemySlot {
    Moby *moby; /* 0x00 */
    char pad_04[0x16];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} EnemySlot;

typedef struct EnemyWaveState {
    EnemySlot slots[12]; /* 0x000 */
} EnemyWaveState;

typedef struct KudzuSceneParams {
    int unk_00; /* 0x00 */
    Moby *wave; /* 0x04 */
    int unk_08; /* 0x08 */
    Moby *camera; /* 0x0C */
    Moby *cameraTarget; /* 0x10 */
} KudzuSceneParams;

typedef struct PLAYER PLAYER;

extern Moby *D_L23_0020C584;
extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
typedef MATRIX4 *(*CameraUpdateFunc)(float *pos, float *target, int id, void *context);

extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdateFunc func, void *context);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *pos, float *target, int id, void *context);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

static __inline__ void FlagEnemies(Moby *wave)
{
    EnemyWaveState *state = wave->state;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].moby != 0) {
            ((EnemyWaveState *)wave->state)->slots[i].flags |= 8;
            state->slots[i].moby->flags |= 0x800;
        }
    }
}

void KudzuScene_Activate__FP4Moby(Moby *self)
{
    KudzuSceneParams *params = self->params;
    MobyType *type;
    PLAYER *player;
    unsigned int i;

    D_L23_0020C584 = self;
    type = MOBY_GetType__FUi(0x52E9E478);
    for (i = 0; i < type->count; i++) {
        Moby *moby = &type->mobies[i];

        if (moby->mode == 2) {
            moby->mode = 0;
            moby->timer = 0.0f;
            break;
        }
    }
    player = g_pActivePlayer;
    CONTROLLER_SetActiveContext__FUi(0);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, &self->matrix);
    PLAYER_SetInvulnerbilityTimer__Ff(1.0f);
    if (params->wave != 0) {
        FlagEnemies(params->wave);
    }
    LookAt(&params->camera->matrix, &params->cameraTarget->matrix.pos, &G_UpVector);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
    self->mode = 1;
    self->phase = 4;
    self->timer = 0.0f;
}
