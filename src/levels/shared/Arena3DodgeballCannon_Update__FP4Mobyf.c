/* Arena3DodgeballCannon_Update__FP4Mobyf -- 2204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a dodgeball cannon while it has balls and a rate of fire. Without a
 * target it gathers the player's moby and the twelve players of the court that
 * stand inside its area, except the one it shot last, takes one of them, and
 * turns back to its rest direction when there is none. With a target it draws
 * the reticle, turns to the target and fires a ball with sound and sparks each
 * time the reload time is over. A target that leaves the area is let go.
 * The squares of the distances lose their fraction. The shortest one is never
 * updated, so every candidate nearer than the start value replaces the one
 * before it. The fourth components of the computed side and up axes are set to
 * zero. As in the retail code, the position copied with the matrix for the ball
 * is overwritten with the muzzle before it is read.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Trigger Trigger;
typedef struct Reticle { char pad_00[4]; } Reticle;
typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;

typedef struct CourtPlayer {
    struct Moby *moby;              /* 0x00 */
    char pad_04[0x1C];
} CourtPlayer;

typedef struct CourtState {
    CourtPlayer players[12];        /* 0x00 */
} CourtState;

typedef struct CourtMoby {
    char pad_00[0x58];
    CourtState *state;              /* 0x58 */
} CourtMoby;

typedef struct CannonParams {
    const Trigger *area;            /* 0x00 */
    CourtMoby *court;               /* 0x04 */
} CannonParams;

typedef struct CannonState {
    char pad_00[8];
    VEC3 forward;                   /* 0x08 */
    char pad_14[4];
    float fireRate;                 /* 0x18 */
    unsigned char stock;            /* 0x1C */
    char pad_1D[3];
    struct Moby *lastTarget;        /* 0x20 */
    struct Moby *target;            /* 0x24 */
    Reticle reticle;                /* 0x28 */
} CannonState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    CannonParams *params;           /* 0x54 */
    CannonState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE D_L14_003D5858;
extern int Arena3DodgeballCannon_IsActive__FP4Moby(Moby *moby);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(int index);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *vector, const VEC4 *other, float angle);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *self, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int color);
extern Moby *Arena3Dodgeball_Fire__FP7MATRIX4(MATRIX4 *matrix);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int follow, float range, unsigned char number, int flag);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern float sqrtf(float x);

#define V3(v) ((VEC3 *)&(v))

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (square < 9.5367431640625e-07f)
        return 0;
    inv = 1.0f / sqrtf(square);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return 1;
}

/* The unit vector, or no change and 0 when it is too short. */
static __inline__ unsigned char MakeUnit(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inv;

    if (square < 9.5367431640625e-07f)
        return 0;
    length = sqrtf(square);
    inv = 1.0f / length;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

/* Squares the side and up axes to the forward axis, with the world's up. */
static __inline__ void FixAxes(MATRIX4 *m)
{
    Cross(V3(m->right), &G_UpVector, V3(m->forward));
    m->right.w = 0.0f;
    Normalize(V3(m->right));
    Cross(V3(m->up), V3(m->forward), V3(m->right));
    m->up.w = 0.0f;
}

static __inline__ void SetForward(MATRIX4 *m, const VEC3 *forward)
{
    Copy3(V3(m->forward), forward);
    FixAxes(m);
}

static __inline__ void TurnForward(MATRIX4 *m, const VEC4 *forward, float angle)
{
    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&m->forward, &m->forward, forward, angle);
    FixAxes(m);
}

/* Turns a matrix to a direction by no more than a tenth of a radian. */
static __inline__ void TurnTowards(MATRIX4 *m, const VEC3 *forward)
{
    const VEC4 *target = (const VEC4 *)forward;

    if (VEC_AngleBetweenVectors__FPC4VEC3T0b(V3(m->forward), forward, 0) < 0.1f)
        SetForward(m, forward);
    else
        TurnForward(m, target, 0.1f);
}

/* The square of the distance on the ground. */
static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Arena3DodgeballCannon_Update__FP4Mobyf(Moby *self, float dt)
{
    CannonParams *params = self->params;
    CannonState *state = self->state;

    if (!Arena3DodgeballCannon_IsActive__FP4Moby(self))
        return;
    if (state->target == 0) {
        Moby *found[13];
        VEC3 playerPos;
        unsigned int count = 0;
        unsigned int i;
        float best;
        Moby *target;

        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &playerPos);
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, &playerPos)) {
            Moby *player = ENEMYTARGET_GetTargetMoby__FUi(0);

            if (state->lastTarget != player)
                found[count++] = player;
        }
        for (i = 0; i < 12; i++) {
            Moby *moby = params->court->state->players[i].moby;

            if (moby != 0 && state->lastTarget != moby
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, V3(moby->matrix.pos)))
                found[count++] = moby;
        }
        best = 1e30f;
        target = 0;
        for (i = 0; i < count; i++) {
            unsigned int distance = DistanceSquaredXZ(&found[i]->matrix.pos, &self->matrix.pos);

            if (distance < best)
                target = found[i];
        }
        if (target != 0) {
            state->target = target;
        } else {
            TurnTowards(&self->matrix, &state->forward);
            self->timer = 0.0f;
            state->lastTarget = 0;
        }
    } else if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, V3(state->target->matrix.pos))) {
        state->target = 0;
    } else {
        VEC3 aim;
        VEC3 toTarget;

        Copy3(&aim, V3(state->target->matrix.pos));
        Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &aim, &G_UpVector, 0.05f, 0);
        aim.y += 0.35f;
        Sub(&toTarget, &aim, V3(self->matrix.pos));
        if (MakeUnit(&toTarget))
            TurnTowards(&self->matrix, &toTarget);
        self->timer += state->fireRate * dt;
        if (self->timer >= 1.0f) {
            VEC3 muzzle;
            MATRIX4 matrix;

            AddScaled(&muzzle, V3(self->matrix.pos), V3(self->matrix.forward), 1.1f);
            matrix = self->matrix;
            Copy3(V3(matrix.pos), &muzzle);
            if (Arena3Dodgeball_Fire__FP7MATRIX4(&matrix)) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D5858, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x1E, &muzzle);
                state->stock--;
                state->lastTarget = state->target;
                state->target = 0;
                self->timer = 0.0f;
            }
        }
    }
}
