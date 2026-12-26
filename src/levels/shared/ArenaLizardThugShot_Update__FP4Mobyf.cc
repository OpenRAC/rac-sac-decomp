/* ArenaLizardThugShot_Update__FP4Mobyf -- 2052 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a lizard thug's shot. While it charges it only grows and leaves smoke along its path.
 * Afterwards it flies forward until it is two seconds old or meets something, which it damages and
 * bursts on; when its owner has planted a homing beacon the shot turns toward it.
 *
 * As in the retail code, the fourth components of the axes of the smoke matrix are stored twice
 * before they are read: those of the side and up axes are set to zero both times, and the one
 * copied with the forward axis is replaced by zero.
 *
 * C++ source: the point of the impact and the direction of the beacon share one stack slot in the
 * retail code, because each lives in its own block.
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

typedef struct ShotState {
    struct Moby *owner; /* 0x00 */
    int unk_04; /* 0x04 */
    float charge; /* 0x08 */
    float turnSpeed; /* 0x0C */
    unsigned char charging; /* 0x10 */
    unsigned char passed; /* 0x11 */
} ShotState;

typedef struct MobyType {
    char pad_00[0x20];
    int (*hit)(struct Moby *self, float damage, int type, int strength, const VEC4 *at, const VEC3 *direction, struct Moby *source); /* 0x20 */
} MobyType;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyForms {
    int unk_00;
    MobyForm *entries; /* 0x04 */
} MobyForms;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    void *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    ShotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
    int kind; /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

struct SOUND_ASSET_HANDLE;
extern "C" int G_levelId;
extern "C" const VEC3 G_UpVector;
extern "C" const struct SOUND_ASSET_HANDLE D_L03_003D6620;
extern "C" const float D_L03_002D4D60[];
extern "C" const float D_L03_002D4D68[];
extern "C" float sqrtf(float x);
extern "C" void ArenaLizardThugShot_EmitSmoke__FfPC7MATRIX4(float offset, const MATRIX4 *matrix);
extern "C" float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern "C" int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern "C" int GLOBALVARS_IsInReplayMode__Fv(void);
extern "C" float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern "C" int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern "C" int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern "C" int ArenaLizardThug_GetActiveHomingBeacon__FP4Moby(Moby *moby);
extern "C" void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *direction, float *speed, const VEC3 *target, float strength, float damping);
extern "C" void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *position);
extern "C" unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern "C" void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Builds a matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ VEC3 *GetForward(Moby *self)
{
    return (VEC3 *)&self->matrix.forward;
}

/* Gives the owner of the shot, or nothing when it is no longer alive. */
static __inline__ Moby *GetOwner(Moby *const *link)
{
    Moby *owner = *link;

    if (owner != 0) {
        owner = (owner->flags & 1) ? owner : 0;
    }
    return owner;
}

static __inline__ const VEC3 *GetPosition(const Moby *self)
{
    return (const VEC3 *)&self->matrix.pos;
}

static __inline__ int IsTimeOver(Moby *self, float deltaTime)
{
    self->timer += deltaTime;
    return self->timer >= 2.0f;
}

/* Turns a vector into a direction and returns its length; a null vector gives the fallback. */
static __inline__ float NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, inverse;

    if (lengthSq < 9.5367431640625e-07f) {
        Copy3(v, fallback);
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    inverse = 1.0f / length;
    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
    return length;
}

/* Gives the distance the shot flies in one update. */
static __inline__ float GetStep()
{
    return MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.4f;
}

/* Tells whether a beacon sits on its target. */
static __inline__ bool IsAttached(const Moby *m)
{
    return m->mode == 3;
}

static __inline__ unsigned int GetId(const Moby *moby)
{
    return ((const MobyForms *)moby->type)->entries[moby->form].id;
}

static __inline__ float GetDamage(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetDamageType(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetDamageStrength(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

extern "C" void ArenaLizardThugShot_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    ShotState *state = self->state;

    if (state->charging) {
        state->charge += 0.01f;
        if (state->charge > 0.2f) {
            state->charge = 0.2f;
        }
        {
            MATRIX4 matrix;

            BuildBasis(&matrix, &self->matrix.up, (const VEC3 *)&self->matrix.forward);
            Copy3((VEC3 *)&matrix.pos, (const VEC3 *)&self->matrix.pos);
            SetAffine(&matrix);
            ArenaLizardThugShot_EmitSmoke__FfPC7MATRIX4(2.0f, &matrix);
        }
    } else {
        int expired = IsTimeOver(self, deltaTime);
        CollSurfaceInfo info;
        float distance = 0.0f;
        Moby *owner = GetOwner(&state->owner);
        Moby *beacon;

        if (expired || MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
                &distance, &info, GetPosition(self), GetForward(self),
                GetStep(), 40, 0, owner, 0, 0)) {
            VEC4 impact;

            PointAlong((VEC3 *)&impact, GetPosition(self), GetForward(self), distance);
            impact.w = 1.0f;
            if (!expired && owner != 0 && info.kind == 2) {
                MobyType *type = (MobyType *)info.moby->type;

                if (type->hit != 0) {
                    float damage = GetDamage(GetId(owner), 0xF45AA6A3);
                    int damageType = GetDamageType(GetId(owner), 0xF45AA6A3);
                    int strength = GetDamageStrength(GetId(owner), 0xF45AA6A3);

                    if (type->hit(info.moby, damage, damageType, strength, &impact, GetForward(self), self) == 5) {
                        return;
                    }
                }
            }
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(45, (const VEC3 *)&impact);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D6620, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }

        AddScaled((VEC3 *)GetPosition(self), GetForward(self),
            GetStep());

        beacon = 0;
        if (owner != 0) {
            beacon = (Moby *)ArenaLizardThug_GetActiveHomingBeacon__FP4Moby(owner);
        }
        if (beacon != 0 && IsAttached(beacon)) {
            VEC3 direction;
            float range;

            Subtract(&direction, (const VEC3 *)&beacon->matrix.pos, (const VEC3 *)&self->matrix.pos);
            range = NormalizeOr(&direction, GetForward(self));
            if (direction.x * GetForward(self)->x + direction.z * GetForward(self)->z > 0.5f) {
                if (range > 3.0f && !state->passed) {
                    int stage = (int)state->charge;

                    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(GetForward(self), &state->turnSpeed, &direction,
                        D_L03_002D4D60[stage], D_L03_002D4D68[stage]);
                    Cross(&self->matrix.right, &G_UpVector, &self->matrix.forward);
                    self->matrix.right.w = 0.0f;
                    Normalize(&self->matrix.right);
                    Cross(&self->matrix.up, (const VEC3 *)&self->matrix.forward, &self->matrix.right);
                    self->matrix.up.w = 0.0f;
                } else {
                    state->passed = 1;
                }
            }
        }
    }
}
