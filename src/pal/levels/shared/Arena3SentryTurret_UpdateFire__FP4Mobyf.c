/* Arena3SentryTurret_UpdateFire__FP4Mobyf -- 2636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the reticles of the pending targets, turns the turret and fires its current weapon from both barrels.
 * Returns true once every target has been shot at.
 *
 * As in the retail code, the hunter shot's direction is copied whole and its
 * height is then overwritten with zero, and the fourth component of the first
 * weapon's direction is copied without having been set.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 left, up, at, pos; } MATRIX4;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct Reticle { char pad_00[0x28]; } Reticle;

typedef struct SentryTurret {
    char pad_00[0x4C];
    int projectile;             /* 0x4C */
    char pad_50[0x14];
    VEC3 targets[3];            /* 0x64 */
    Reticle reticles[3];        /* 0x88 */
    unsigned int targetCount;   /* 0x100 */
    unsigned int targetIndex;   /* 0x104 */
    unsigned int shot;          /* 0x108 */
    unsigned int shotCount;     /* 0x10C */
} SentryTurret;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    SentryTurret *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC4 D_L14_002D3FC0;
extern const VEC4 D_L14_002D3FD0;
extern unsigned char D_L14_00294A09;
extern SoundHandle D_L14_003D5880;
extern SoundHandle D_L14_003D5888;
extern SoundHandle D_L14_003D5890[];

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *self, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int flags);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int Arena3SentryTurret_UpdateFacing__FP4Mobyf(Moby *moby, float dt);
extern void Arena3SentryTurret_UpdateTargetAngles__FP4Moby(Moby *moby);
extern void Arena3SentryTurret_DoFirstMissileCutScene__FP4Moby(Moby *moby);
extern Moby *PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff(Moby *owner, MATRIX4 *m, float speed, float range, float damage);
extern Moby *ArenaHunterDroneShot_Spawn__FP4VEC4T0ff(VEC4 *pos, VEC4 *dir, float speed, float life);
extern Moby *Arena3SentryGunMissile_Launch__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int first);
extern void Arena3SentryGunPoisonCloud_Launch__FP4VEC3T0(VEC3 *from, VEC3 *to);

#define SPREAD_RADIUS 4.25f

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec4Copy(VEC4 *out, const VEC4 *v) { out->x = v->x; out->y = v->y; out->z = v->z; out->w = v->w; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3AddTo(VEC3 *out, const VEC3 *v) { out->x += v->x; out->y += v->y; out->z += v->z; }

static __inline__ void Vec3Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-7f)) {
        float inv = 1.0f / sqrtf(len2);

        out->x = v->x * inv;
        out->y = v->y * inv;
        out->z = v->z * inv;
    }
}

/* Takes the fallback when the vector is too short. */
static __inline__ void Vec3NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 9.5367431640625e-7f) {
        Vec3Copy(out, fallback);
    } else {
        float len = sqrtf(len2);
        float inv = 1.0f / len;

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * (rand() * 4.6566128730773926e-10f);
}

/* Moves a target to a random place of the circle around it. */
static __inline__ void Scatter(VEC3 *target, VEC4 *offset)
{
    float reach;

    offset->z = RandRange(-SPREAD_RADIUS, SPREAD_RADIUS);
    reach = sqrtf(SPREAD_RADIUS * SPREAD_RADIUS - offset->z * offset->z);
    offset->x = RandRange(-reach, reach);
    Vec3AddTo(target, (VEC3 *)offset);
}

static __inline__ int ShowsReticles(SentryTurret *self) { return self->projectile != 1; }

unsigned char Arena3SentryTurret_UpdateFire__FP4Mobyf(Moby *moby, float dt)
{
    SentryTurret *self = moby->state;
    VEC4 vecA, vecB, vecC;
    MATRIX4 m;
    Moby *shot;
    unsigned int i;

    if (self->targetCount == 0)
        return 1;
    if (ShowsReticles(self)) {
        for (i = self->targetIndex; i < self->targetCount; i++)
            Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&self->reticles[i], &self->targets[i], &G_UpVector, 0.05f, 0);
    }
    if (moby->timer > 0.0f)
        return 0;
    if (!Arena3SentryTurret_UpdateFacing__FP4Mobyf(moby, dt))
        return 0;

    switch (self->projectile) {
    case 0:
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecB, &moby->matrix, &D_L14_002D3FD0);
        Vec3Copy((VEC3 *)&vecA, &self->targets[self->targetIndex]);
        Vec3Sub((VEC3 *)&vecC, (VEC3 *)&vecA, (VEC3 *)&vecB);
        Vec3NormalizeOr((VEC3 *)&vecC, (VEC3 *)&vecC, (VEC3 *)&moby->matrix.at);
        Vec4Copy(&m.at, &vecC);
        Vec3Cross((VEC3 *)&m.left, &G_UpVector, (VEC3 *)&vecC);
        m.left.w = 0.0f;
        Vec3Normalize((VEC3 *)&m.left, (VEC3 *)&m.left);
        Vec3Cross((VEC3 *)&m.up, (VEC3 *)&m.at, (VEC3 *)&m.left);
        m.up.w = 0.0f;
        Vec3Copy((VEC3 *)&m.pos, (VEC3 *)&vecB);
        PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff(moby, &m, 60.0f, 32.0f, 1.0f);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecB, &moby->matrix, &D_L14_002D3FC0);
        Vec3Copy((VEC3 *)&m.pos, (VEC3 *)&vecB);
        PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff(moby, &m, 60.0f, 32.0f, 1.0f);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L14_003D5880, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        moby->timer = 0.25f;
        break;
    case 1:
        vecB.y = 0.0f;
        Vec3Copy((VEC3 *)&vecA, &self->targets[self->targetIndex]);
        Scatter((VEC3 *)&vecA, &vecB);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecC, &moby->matrix, &D_L14_002D3FD0);
        Arena3SentryGunMissile_Launch__FPC4VEC3T0b((VEC3 *)&vecC, (VEC3 *)&vecA, D_L14_00294A09 ^ 1);
        Vec3Copy((VEC3 *)&vecA, &self->targets[self->targetIndex]);
        Scatter((VEC3 *)&vecA, &vecB);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecC, &moby->matrix, &D_L14_002D3FC0);
        Arena3SentryGunMissile_Launch__FPC4VEC3T0b((VEC3 *)&vecC, (VEC3 *)&vecA, D_L14_00294A09 ^ 1);
        moby->timer = 0.5f;
        Arena3SentryTurret_DoFirstMissileCutScene__FP4Moby(moby);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L14_003D5888, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    case 2:
        Vec4Copy(&vecB, &moby->matrix.at);
        vecB.y = 0.0f;
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecA, &moby->matrix, &D_L14_002D3FD0);
        ArenaHunterDroneShot_Spawn__FP4VEC4T0ff(&vecA, &vecB, 9.0f * (1.0f / 25.0f), 3.0f);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecA, &moby->matrix, &D_L14_002D3FC0);
        shot = ArenaHunterDroneShot_Spawn__FP4VEC4T0ff(&vecA, &vecB, 9.0f * (1.0f / 25.0f), 3.0f);
        moby->timer = 1.5f;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L14_003D5890[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(shot, &D_L14_003D5890[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    case 3:
        vecB.y = 0.0f;
        Vec3Copy((VEC3 *)&vecA, &self->targets[self->targetIndex]);
        Scatter((VEC3 *)&vecA, &vecB);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecC, &moby->matrix, &D_L14_002D3FD0);
        Arena3SentryGunPoisonCloud_Launch__FP4VEC3T0((VEC3 *)&vecC, (VEC3 *)&vecA);
        Vec3Copy((VEC3 *)&vecA, &self->targets[self->targetIndex]);
        Scatter((VEC3 *)&vecA, &vecB);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&vecC, &moby->matrix, &D_L14_002D3FC0);
        Arena3SentryGunPoisonCloud_Launch__FP4VEC3T0((VEC3 *)&vecC, (VEC3 *)&vecA);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L14_003D5888, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        moby->timer = 0.5f;
        break;
    }

    if (++self->shot >= self->shotCount) {
        self->shot = 0;
        if (++self->targetIndex >= self->targetCount) {
            if (self->projectile == 1)
                D_L14_00294A09 = 1;
            return 1;
        }
    }
    Arena3SentryTurret_UpdateTargetAngles__FP4Moby(moby);
    return 0;
}
