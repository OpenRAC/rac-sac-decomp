/* KudzuTentacleScene_Update__FP4Mobyf -- 1928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the scene in which the hero is slapped by the Kudzu tentacle: blends to a camera that
 * looks at the actor, moves the actor, sets off the explosion and gives the camera back.
 * The retail code clears the last component of the right and forward axes twice
 * while it builds the camera; both stores are kept.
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
    char pad_46[0xE];
    struct KudzuTentacleSceneParams *params; /* 0x54 */
    struct KudzuTentacleSceneState *state; /* 0x58 */
    char pad_5C[0x8];
    int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

struct Trigger;
struct PLAYER;

typedef struct KudzuTentacleSceneParams {
    Moby *tentacle; /* 0x00 */
    struct Trigger *trigger; /* 0x04 */
    const MATRIX4 *playerMatrix; /* 0x08 */
} KudzuTentacleSceneParams;

typedef struct BlendToCameraContext {
    char pad_00[0x6C];
} BlendToCameraContext;

typedef struct SporesplosionGroup {
    char pad_00[0x24];
    int numActive; /* 0x24 */
} SporesplosionGroup;

typedef struct KudzuTentacleSceneState {
    MATRIX4 camera; /* 0x00 */
    BlendToCameraContext blend; /* 0x40 */
    SporesplosionGroup explosion; /* 0xAC */
} KudzuTentacleSceneState;

extern struct PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern VEC3 D_L23_00243B28;

extern float sqrtf(float x);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const MATRIX4 *from, float speed, BlendToCameraContext *context);
extern void CAMDRIVER_Reset__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(struct PLAYER *player, const MATRIX4 *matrix);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void KudzuTentacle_Slap__FP4Moby(Moby *tentacle);
extern void PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(Moby *moby, SporesplosionGroup *group);

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

/* Builds the other two axes of a matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, up);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Places a point given in the space of a matrix into the world. */
static __inline__ void TransformPoint(VEC4 *out, const MATRIX4 *m, const VEC3 *point)
{
    AddScaled(out, &m->pos, &m->right, point->x);
    AddScaled(out, out, &m->up, point->y);
    AddScaled(out, out, &m->forward, point->z);
}

void KudzuTentacleScene_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    KudzuTentacleSceneParams *params = self->params;
    KudzuTentacleSceneState *state = self->state;

    if (self->mode == 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            VEC3 target;

            TransformPoint(&state->camera.pos, &self->matrix, &D_L23_00243B28);
            Copy3(&target, &self->matrix.pos);
            target.y += 1.5f;
            LookAt(&state->camera, &target, &G_UpVector);
            SetAffine(&state->camera);
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &state->camera,
                g_cam_HasBeenUpdated ? &g_cam_worldMat : 0, -1.0f / 25.0f, &state->blend);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            CONTROLLER_SetActiveContext__FUi(0);
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, params->playerMatrix);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 6, 0.125f, 0, 1, 0.0f);
            self->timer = 0.0f;
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        TransformPoint(&state->camera.pos, &self->matrix, &D_L23_00243B28);
        AddScaled(&self->matrix.pos, &self->matrix.pos, &self->matrix.forward, 6.5f * (1.0f / 25.0f));
        GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.pos, 3.0f, 0, 1);
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.5f) {
            params->tentacle->flags &= ~0x10;
            KudzuTentacle_Slap__FP4Moby(params->tentacle);
            self->timer = 0.0f;
            self->mode = 3;
        }
    } else if (self->mode == 3) {
        AddScaled(&self->matrix.pos, &self->matrix.pos, &self->matrix.forward, 6.5f * (1.0f / 25.0f));
        GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.pos, 3.0f, 0, 1);
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.6f) {
            self->flags |= 0x20;
            PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(self, &state->explosion);
            self->timer = 0.0f;
            self->mode = 4;
        }
    } else if (self->mode == 4) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.5f && state->explosion.numActive <= 0) {
            CAMDRIVER_Reset__Fv();
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &state->camera, -1.0f / 25.0f,
                &state->blend);
            CONTROLLER_SetActiveContext__FUi(2);
            self->timer = 0.0f;
            self->mode = 5;
        }
    } else if (self->mode == 5) {
        self->timer += 1.0f / 25.0f;
        if (self->timer > 1.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
