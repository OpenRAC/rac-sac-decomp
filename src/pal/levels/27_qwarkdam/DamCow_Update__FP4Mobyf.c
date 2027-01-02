/* DamCow_Update__FP4Mobyf -- 1928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a stampeding cow along its curve or straight ahead, hurts the player it
 * runs into, and lets it tumble off the end of the dam until it is out of sight.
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

typedef struct CollPrims {
    unsigned char count; /* 0x00 */
    char pad_01[0x3];
    void *prims; /* 0x04 */
} CollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    CollPrims *prims; /* 0x10 */
    void *mesh; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    struct CowState *state; /* 0x58 */
} Moby;

typedef struct CowState {
    char pad_00[0x18];
    struct Curve *curve; /* 0x18 */
    float endX; /* 0x1C */
    float laneZ; /* 0x20 */
    float fallSpeed; /* 0x24 */
    VEC3 curveVelocity; /* 0x28 */
    float turnAngle; /* 0x34 */
    float turnSpeed; /* 0x38 */
    unsigned char curveStarted; /* 0x3C */
    unsigned char curvePoint; /* 0x3D */
} CowState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
    char pad_264[0x10];
    float health; /* 0x274 */
} PLAYER;

struct SpringParams;
struct SOUND_ASSET_HANDLE;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern unsigned int g_frameCount;
extern const VEC3 G_UpVector;
extern const struct SpringParams D_L27_002427F0;
extern unsigned int D_L27_0020B73C;
extern unsigned int D_L27_0020B740;
extern const struct SOUND_ASSET_HANDLE D_L27_00340F98;

extern float sqrtf(float x);
extern unsigned char GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(VEC4 *pos, VEC3 *velocity, const struct Curve *curve, unsigned char *point, float speed, unsigned char *started, float smooth, int flatten, VEC3 *direction, float *distance, int stop);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *angle, float *speed, const VEC3 *direction, const struct SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *DamStampede_GetActive__Fv(void);
extern Moby *DamStampede_GetAvoidTriggers__FP4Moby(Moby *stampede);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *triggers, VEC4 *pos);
extern unsigned char MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *pos, float radius, const void *prims, int count, const void *matrix);
extern unsigned char COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos, float radius, const void *mesh, const void *matrix);
extern void GCP_Kill__FP6PLAYER13PLR_KILL_TYPE(PLAYER *player, int type);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int enemy, unsigned int attack, VEC4 *pos, VEC4 *direction, Moby *source);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const struct SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);

#define COW_SCALE 5.0f
#define COW_HASH 0xD9D4BCC4

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleBasis(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

static __inline__ void CopyXZ(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void ScaleXZ(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->z = in->z * scale;
}

static __inline__ void Add(VEC4 *out, const VEC4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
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
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ unsigned char TouchesMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->prims != 0) {
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, radius, form->prims->prims, form->prims->count, moby);
    }
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->mesh, moby);
}

void DamCow_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    CowState *state = self->state;

    if (self->mode == 0) {
        unsigned char finished = 0;
        VEC3 point;

        if (state->curve != 0) {
            finished = GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(
                &self->matrix.pos, &state->curveVelocity, state->curve, &state->curvePoint, 30.0f * (1.0f / 25.0f),
                &state->curveStarted, 1.1f, 1, &point, 0, 1);
            ScaleBasis(&self->matrix, 1.0f / COW_SCALE);
            GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
                &self->matrix, &state->turnAngle, &state->turnSpeed, &point, &D_L27_002427F0);
            ScaleBasis(&self->matrix, COW_SCALE);
            MOBY_Moved__FP4Moby(self);
        } else {
            self->matrix.pos.x += 25.5f * (1.0f / 25.0f);
            TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(
                DamStampede_GetAvoidTriggers__FP4Moby(DamStampede_GetActive__Fv()), &self->matrix.pos);
            self->matrix.pos.z = (state->laneZ - self->matrix.pos.z) * 0.12f + self->matrix.pos.z;
            MOBY_Moved__FP4Moby(self);
        }

        if (self->matrix.pos.x >= state->endX || finished) {
            state->fallSpeed = 0.0f;
            self->mode = 1;
        }

        if (TouchesMoby((VEC3 *)&self->matrix.pos, 1.5f, g_pActivePlayer.player->moby)) {
            if ((float)(g_frameCount - D_L27_0020B740) >= 37.0f) {
                D_L27_0020B73C++;
                g_pActivePlayer.player->health = 3.0f - (float)D_L27_0020B73C;
                if (g_pActivePlayer.player->health < 0.0f) {
                    g_pActivePlayer.player->health = 0.0f;
                }
                D_L27_0020B740 = g_frameCount;
            }
            if (D_L27_0020B73C >= 3) {
                GCP_Kill__FP6PLAYER13PLR_KILL_TYPE(g_pActivePlayer.player, 0);
            } else {
                ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(
                    0, COW_HASH, COW_HASH, &self->matrix.pos, &self->matrix.forward, self);
            }
            CopyXZ(&point, &self->matrix.pos);
            point.y = 7.5f;
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2C, &point);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L27_00340F98, (VEC3 *)&self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    } else if (self->mode == 1) {
        VEC4 velocity;

        state->fallSpeed += -9.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
        ScaleXZ(&velocity, &self->matrix.forward, 5.1f * (1.0f / 25.0f));
        velocity.y = state->fallSpeed;
        Add(&self->matrix.pos, &velocity);
        velocity.w = 0.0f;
        Normalize(&velocity);
        BuildBasis(&self->matrix, &velocity, &G_UpVector);
        ScaleBasis(&self->matrix, COW_SCALE);
        if (self->matrix.pos.y <= -16.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
