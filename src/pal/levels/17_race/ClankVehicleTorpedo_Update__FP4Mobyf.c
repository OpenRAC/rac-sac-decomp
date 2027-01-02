/* ClankVehicleTorpedo_Update__FP4Mobyf -- 1752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steers the torpedo towards its target along the floor, feeds its spray and
 * trail, and detonates it when it hits something, leaves the floor or runs out of time.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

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

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    struct TorpedoState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct BoatSpray {
    int unk_00;
} BoatSpray;

typedef struct BoatTrail {
    char pad_00[0x24];
} BoatTrail;

typedef struct TorpedoState {
    Moby *target; /* 0x00 */
    Moby *owner; /* 0x04 */
    float turnSpeed; /* 0x08 */
    BoatSpray spray; /* 0x0C */
    BoatTrail trail; /* 0x10 */
    VEC3 lastPos; /* 0x34 */
} TorpedoState;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
    int kind; /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

#define TYPE_OBSTACLE 0xC469A500
#define TYPE_OBSTACLE_FAKE 0xAD85663D
#define TYPE_MINE 0xA8B877EB

#define TORPEDO_STEP (60.0f * 0.44704f * (1.0f / 25.0f))    /* 60 miles per hour */

extern const char D_L17_001FA068[];
extern const char D_L17_001FA0C0[];
extern const VEC3 D_L17_0022D5C8;
extern const VEC3 D_L17_0022F250;
extern const char D_L17_0022F260[];

extern float sqrtf(float x);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern int ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(
    Moby **targets, int count, const MATRIX4 *from, const void *config);
extern const VEC3 *VehicleObstacle_GetTargetPos__FP4Moby(Moby *obstacle);
extern const VEC3 *VehicleObstacleMine_GetTargetPos__FP4Moby(Moby *mine);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(VEC2 *direction, float *speed, const VEC2 *target,
                                                       float strength, float damping);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *layer,
                                                                    Moby **section);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b,
    const Moby *ignore, unsigned int layers, unsigned int d);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(
    const VEC3 *center, float radius, int a, int b, int c, int category, unsigned int layers);
extern int VehicleSection_ClampToFloor__FP4VEC3fT0Pi(VEC3 *pos, float height, VEC3 *normal, int *layer);
extern void ClankVehicleTorpedo_Detonate__FP4Moby(Moby *self);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *forward,
                                                 const VEC3 *side);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *at, const VEC3 *upHint,
                                                 const VEC3 *side);
extern void BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(
    BoatSpray *spray, const MATRIX4 *matrix, const VEC3 *velocity, float speed, const VEC3 *offset, const void *config);
extern void BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(
    BoatTrail *trail, const VEC3 *pos, const VEC3 *up, const VEC3 *forward, const void *config, float strength,
    int hidden);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *delta, float scale)
{
    v->x += delta->x * scale;
    v->y += delta->y * scale;
    v->z += delta->z * scale;
}

static __inline__ void Unflatten(VEC3 *out, const VEC2 *in)
{
    out->x = in->x;
    out->y = 0.0f;
    out->z = in->y;
}

/* Drops the height of a direction. */
static __inline__ void Flatten(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Set2(VEC2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static __inline__ void Normalize2D(VEC2 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y);

    Set2(v, inv * v->x, inv * v->y);
}

/* Normalizes a vector and returns the length it had. */
static __inline__ float NormalizeLength2D(VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float len;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    len = sqrtf(scale);
    scale = one / len;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return len;
}

/* Normalizes a vector, or takes another direction when it is too short. */
static __inline__ const VEC3 *NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *other)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        Copy3(out, other);
    } else {
        inv = 1.0f / sqrtf(len2);
        Set3(out, inv * in->x, inv * in->y, inv * in->z);
    }
    return out;
}

static __inline__ void LookAlong(MATRIX4 *m, const VEC3 *forward, const VEC3 *up, const VEC3 *side)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22((VEC3 *)&m->right, (VEC3 *)&m->up, forward, up, side);
}

static __inline__ void SetForwardAndPos(MATRIX4 *m, const VEC3 *forward, const VEC3 *pos)
{
    Copy3((VEC3 *)&m->forward, forward);
    Copy3((VEC3 *)&m->pos, pos);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ int IsKind(const CollSurfaceInfo *info, int kind)
{
    return info->kind == kind;
}

static __inline__ int IsOtherSurface(const CollSurfaceInfo *info, const TorpedoState *state)
{
    return !IsKind(info, 2) || info->moby != state->owner;
}

/* Forgets a target that is no longer active or is an obstacle that was already destroyed. */
static __inline__ void DropLostTarget(Moby **target)
{
    Moby *moby = *target;

    if (moby) {
        if ((moby->flags & 7) != 1 || (moby->type->id == TYPE_OBSTACLE && moby->mode == 1)
            || (moby->type->id == TYPE_OBSTACLE_FAKE && moby->mode == 1)) {
            *target = 0;
        }
    }
}

void ClankVehicleTorpedo_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    TorpedoState *state;
    VEC2 direction;
    VEC3 point;
    VEC2 toTarget;
    CollSurfaceInfo info;
    VEC3 oldPos;
    VEC3 up;
    VEC3 heading;
    VEC3 moved;
    MATRIX4 matrix;
    int layer;
    float hit;
    Moby *other;
    const VEC3 *forward;

    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.33333337f, 1.33333337f, 1.33333337f);
    state = self->state;
    DropLostTarget(&state->target);
    if (!state->target) {
        ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(
            &state->target, 1, &self->matrix, D_L17_001FA068);
    }

    Flatten(&direction, (const VEC3 *)&self->matrix.forward);
    Normalize2D(&direction);
    if (state->target) {
        Moby *target = state->target;

        if (target->type->id == TYPE_OBSTACLE) {
            Copy3(&point, VehicleObstacle_GetTargetPos__FP4Moby(target));
        } else if (target->type->id == TYPE_MINE) {
            Copy3(&point, VehicleObstacleMine_GetTargetPos__FP4Moby(target));
        } else {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, &point, 0, 0);
        }
        SubtractFlat(&toTarget, &point, (const VEC3 *)&self->matrix.pos);
        if (NormalizeLength2D(&toTarget) <= 3.0f) {
            MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(&direction, &state->turnSpeed, &toTarget, 60.0f * (1.0f / 25.0f), 0.135334998f);
        } else {
            MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(&direction, &state->turnSpeed, &toTarget, 45.0f * (1.0f / 25.0f),
                                                       0.223130003f);
        }
    }

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&point, (const VEC3 *)&self->matrix.pos, &layer, 0);
    if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
            &hit, &info, &point, (const VEC3 *)&self->matrix.forward, TORPEDO_STEP, 0x28, 0, self, 1 << layer, 8)) {
        unsigned char blocked = IsOtherSurface(&info, state);

        if (blocked) {
            ClankVehicleTorpedo_Detonate__FP4Moby(self);
            return;
        }
    }

    Copy3(&oldPos, (const VEC3 *)&self->matrix.pos);
    AddScaled((VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.forward, TORPEDO_STEP);
    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&point, (const VEC3 *)&self->matrix.pos, &layer, 0);
    other = MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&point, 0.5f, 0x29, 1, 0xAE3E, 1,
                                                                                  1 << layer);
    if (other && other != state->owner) {
        ClankVehicleTorpedo_Detonate__FP4Moby(self);
        return;
    }

    up = D_L17_0022D5C8;
    if (!VehicleSection_ClampToFloor__FP4VEC3fT0Pi((VEC3 *)&self->matrix.pos, 0.5f, &up, 0)) {
        Copy3((VEC3 *)&self->matrix.pos, &oldPos);
        ClankVehicleTorpedo_Detonate__FP4Moby(self);
        return;
    }

    Unflatten(&heading, &direction);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22((VEC3 *)&self->matrix.right, (VEC3 *)&self->matrix.forward, &up, &heading,
                                         (const VEC3 *)&self->matrix.right);
    Copy3((VEC3 *)&self->matrix.up, &up);

    Subtract(&moved, (const VEC3 *)&self->matrix.pos, &oldPos);
    forward = NormalizeOr((VEC3 *)&matrix.forward, &moved, (const VEC3 *)&self->matrix.forward);
    LookAlong(&matrix, forward, (const VEC3 *)&self->matrix.up,
              (const VEC3 *)&self->matrix.right);
    SetForwardAndPos(&matrix, forward, &oldPos);
    BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&state->spray, &matrix, &moved, TORPEDO_STEP,
                                                                         &D_L17_0022F250, D_L17_001FA0C0);
    BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(
        &state->trail, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.up,
        (const VEC3 *)&self->matrix.forward, D_L17_0022F260, 1.0f, 0);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 0.75f, 0.75f, 0.75f);

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        ClankVehicleTorpedo_Detonate__FP4Moby(self);
    } else {
        Copy3(&state->lastPos, (const VEC3 *)&self->matrix.pos);
    }
}
