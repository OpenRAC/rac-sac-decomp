/* EnemyVehicleTorpedo_UpdateFiring__FP4MobyP4VEC2 -- 1340 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steers the fired torpedo towards its target and moves it, detonating it on
 * what it hits, on a hoverboat that is not hydrofoiling or when its time is up.
 * The game also adds the offset to the local target position after its last use;
 * that sum is never read. The rate of the turn is counted at 1/50 s, its decay
 * still at 1/60 s.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct TorpedoState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed;            /* 0x08 */
    int spray;                  /* 0x0C */
    char trail[0x20];           /* 0x10 */
    unsigned char homing;       /* 0x30 */
    char pad_31[3];
    VEC3 offset;                /* 0x34 */
    float fallSpeed;            /* 0x40 */
    float scale;                /* 0x44 */
    int unk_48;                 /* 0x48 */
    unsigned int sound;         /* 0x4C */
    unsigned char dodged;       /* 0x50 */
} TorpedoState;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float rightW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 forward;               /* 0x20 */
    float forwardW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    TorpedoState *state;        /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void VecCopy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleMoby(Moby *self, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (MATRIX4 *)self, scale, scale, scale);
}

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
    int kind;                   /* 0x14 */
    char pad_18[0x20 - 0x18];
} CollSurfaceInfo;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char torpedoesDodged;  /* 0x08 */
    char pad_09[3];
    unsigned char unk_0C;           /* 0x0C */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;

extern float sqrtf(float x);
extern VEC3 *VehicleObstacle_GetTargetPos__FP4Moby(Moby *moby);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(VEC2 *current, float *speed, const VEC2 *target, float dt, float damping);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *group, Moby **section);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int groups);
extern int ClankHoverBoat_IsHydrofoiling__FP4Moby(Moby *boat);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void EnemyVehicleTorpedo_Detonate__FP4Moby(Moby *self);

static __inline__ void VecAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VecScale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Normalizes a copy of a vector and returns the length it had. */
static __inline__ float Direction(VEC3 *out, const VEC3 *in)
{
    float length;

    VecCopy(out, in);
    length = Length(out);
    VecScale(out, out, 1.0f / length);
    return length;
}

/* Takes the horizontal part of a vector. */
static __inline__ void Vec2Ground(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void Vec2GroundSub(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Vec2Normalize(VEC2 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y);

    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ void Vec2Scale(VEC2 *out, const VEC2 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
}

static __inline__ void Vec2NormalizeSafe(VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;

    if (!(scale < 9.53674316e-07f)) {
        scale = 1.0f / sqrtf(scale);
        Vec2Scale(v, v, scale);
    }
}

void EnemyVehicleTorpedo_UpdateFiring__FP4MobyP4VEC2(Moby *self, VEC2 *heading)
{
    TorpedoState *state = self->state;
    VEC3 target;
    VEC2 toTarget;
    VEC3 velocity;
    VEC3 direction;
    CollSurfaceInfo info;
    VEC3 origin;
    VEC3 step;
    int group;
    float distance;
    float length;

    ScaleMoby(self, 1.0f / state->scale);
    if (state->target->type->id == 0xC469A500) {
        VecCopy(&target, VehicleObstacle_GetTargetPos__FP4Moby(state->target));
    } else if (state->homing) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &target, 0, 0);
    } else {
        VecAdd(&target, &self->pos, &self->forward);
    }
    Vec2Ground(heading, &self->forward);
    Vec2Normalize(heading);
    Vec2GroundSub(&toTarget, &target, &self->pos);
    Vec2NormalizeSafe(&toTarget);
    MU_DampedSpringSlerp2D__FP4VEC2PfPC4VEC2ff(heading, &state->turnSpeed, &toTarget, 60.0f * (1.0f / 50.0f), 0.36787945f);
    VecAdd(&target, &target, &state->offset);
    VecScale(&velocity, &self->forward, 88.0f * 0.44704f * (1.0f / 50.0f));
    VecAdd(&velocity, &velocity, &state->offset);
    length = Direction(&direction, &velocity);
    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&origin, &self->pos, &group, 0);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &origin, &direction, length, 0x28, 0, 8, 1 << group)) {
        int hitMoby = info.kind == 2;

        if (hitMoby && info.moby->type->id == 0x85FDADD9) {
            if (ClankHoverBoat_IsHydrofoiling__FP4Moby(info.moby)) {
                if (g_skillPointTempData.unk_0C >= 1 && g_skillPointTempData.unk_0C <= 63 && !state->dodged) {
                    g_skillPointTempData.torpedoesDodged++;
                    state->dodged = 1;
                }
                state->homing = 0;
            } else {
                HUDHELP_showHelp__FPCciUibT3(0, -150, 0xFFFFFFFF, 1, 0);
                VecCopy(&self->pos, &info.moby->pos);
                EnemyVehicleTorpedo_Detonate__FP4Moby(self);
                return;
            }
        } else if (info.moby != state->owner && !(hitMoby && info.moby->type->id == 0x1027BF63)) {
            VecScale(&step, &self->forward, distance);
            VecAdd(&self->pos, &self->pos, &step);
            EnemyVehicleTorpedo_Detonate__FP4Moby(self);
            return;
        }
    }
    VecAdd(&self->pos, &self->pos, &velocity);
    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        EnemyVehicleTorpedo_Detonate__FP4Moby(self);
    }
}
