/* ShardGun_ReleaseFire__FP4Moby -- 1864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the shard gun: shakes the camera, throws out shells, emits the dust and
 * decals of the blast, damages what is in front of the muzzle and spawns the
 * shards that hit nothing, spread around the aim direction. Clears the charge.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct PLAYER PLAYER;

/* The result of a condition. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

typedef struct ShardGunState {
    PLAYER *owner;                  /* 0x00 */
    float charge;                   /* 0x04 */
    float shardCharge;              /* 0x08 */
} ShardGunState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ShardGunState *state;           /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

typedef struct DUST_SphereEmitter {
    VEC3 center;                    /* 0x00 */
} DUST_SphereEmitter;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                /* 0x00 */
} DUST_ConeEmitter;

typedef struct DECAL_CSRampEmitter {
    char pad_00[8];
    const VEC3 *pos;                /* 0x08 */
    const VEC3 *side;               /* 0x0C */
    const VEC3 *forward;            /* 0x10 */
} DECAL_CSRampEmitter;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern VEC3 D_L03_002D8140;
extern VEC3 D_L03_002D8160;
extern VEC3 D_L03_002D8290;
extern int D_L03_002961E8;
extern DUST_SphereEmitter D_L03_002961F0;
extern DUST_ConeEmitter D_L03_00296230;
extern int D_L03_002962D0;
extern DECAL_CSRampEmitter D_L03_00296378;
extern float D_L03_00296390;
extern float D_L03_00296394;
extern SOUND_ASSET_HANDLE D_L03_003DAA90;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int WEAPON_SetObsructedPos__FP6PLAYERP4VEC3(PLAYER *player, VEC3 *pos);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX43 *out, const MATRIX4 *m);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *velocity);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a4, float distance, unsigned char a6, int a7);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float start, float step);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float start, float step);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count, float start, float step);
extern int ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4(Moby *gun, const VEC3 *pos, MATRIX4 *matrix);
extern unsigned int ShardGun_Collision__FP4MobyPC4VEC3T1fff17WEAPSTAT_DamageIDb(Moby *self, const VEC3 *pos, const VEC3 *dir,
    float range, float width, float closeRange, int damageId, int doDamage);
extern int ShardGunShot_Spawn__FP4MobyPC4VEC3T1ffUib(Moby *gun, const VEC3 *pos, const VEC3 *dir, float range, float charge,
    unsigned int level, int reflected);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* out = v * scale + a + b */
static __inline__ void ScaleAddAdd(VEC3 *out, float scale, const VEC3 *v, const VEC3 *a, const VEC3 *b)
{
    float x = scale * v->x;
    float y = scale * v->y;
    float z = scale * v->z;

    out->x = x + a->x + b->x;
    out->y = y + a->y + b->y;
    out->z = z + a->z + b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* Whether another shell is due: one when there is any charge, never more. */
static __inline__ Bool8 HasShellLeft(int index, const float *charge)
{
    float most = 1.0f;
    Bool8 result;

    result.value = index < *Min(charge, &most);
    return result;
}

static __inline__ float Random01(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float from, float to)
{
    float range = to - from;

    return range * Random01() + from;
}

/* Emit as many particles as fit in the time gathered so far, and keep the rest. */
static __inline__ void EmitSphereOverTime(int system, const DUST_SphereEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

static __inline__ void EmitConeOverTime(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void ShardGun_ReleaseFire__FP4Moby(Moby *self)
{
    ShardGunState *state = self->state;
    PLAYER *owner = state->owner;
    const MATRIX4 *aim;
    VEC3 pos;
    VEC3 dir;
    VEC3 impulse;
    VEC3 shellPos;
    VEC3 offset;
    VEC3 up;
    VEC3 side;
    VEC3 shotDir;
    unsigned int level;
    unsigned int hits;
    unsigned int count;
    unsigned char i;
    int shell;

    FIRSTPERSON_IsActive__FP6PLAYER(owner);
    aim = PLAYER_GetAimMatrix__FP6PLAYER(owner);
    if (!WEAPON_SetObsructedPos__FP6PLAYERP4VEC3(owner, &pos))
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L03_002D8140);
    Copy(&dir, (const VEC3 *)&aim->forward);

    Scale(&impulse, 70.0f, (const VEC3 *)&aim->forward);
    CAMSHAKE_VelocityImpulse__FPC4VEC3(&impulse);

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&shellPos, &self->matrix, &D_L03_002D8160);
    for (shell = 0; HasShellLeft(shell, &state->charge).value; shell++)
        ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4(self, &shellPos, &self->matrix);

    if (GADGET_IsModInstalled__FUiUi(3, 4)) {
        Copy(&offset, (const VEC3 *)&self->matrix.pos);
        GU_ClampToFloor__FP4VEC3fPfb(&offset, 4.0f, 0, 1);
        Add(&offset, &offset, &D_L03_002D8290);
        Copy(&D_L03_002961F0.center, &offset);
        EmitSphereOverTime(D_L03_002961E8, &D_L03_002961F0, &D_L03_00296390, 2.0f);
        D_L03_00296378.pos = &offset;
        D_L03_00296378.forward = &G_AtVector;
        D_L03_00296378.side = &G_LeftVector;
        EmitParticles__FiPC19DECAL_CSRampEmitteriff(D_L03_002962D0, &D_L03_00296378, 1, 0.0f, 0.0f);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAA90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }

    if (state->charge > 0.5f) {
        Scale(&offset, (state->charge + 1.0f) * 100.0f, (const VEC3 *)&aim->forward);
        CAMSHAKE_VelocityImpulse__FPC4VEC3(&offset);
        Copy(&D_L03_00296230.matrix.pos, (const VEC3 *)&self->matrix.pos);
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&D_L03_00296230.matrix, aim);
        EmitConeOverTime(D_L03_002961E8, &D_L03_00296230, &D_L03_00296394, 2.0f);
    }

    level = GADGET_GetData__FUi(3)->level;
    hits = ShardGun_Collision__FP4MobyPC4VEC3T1fff17WEAPSTAT_DamageIDb(self, &pos, &dir, state->charge + 10.0f,
        state->charge + 4.2f, 1.6f, level + 0x11, 1);
    count = (8 - hits) + state->charge * 4.0f;
    for (i = 0; i < count; i++) {
        float angle = Random01() * 2.0f * 3.14159274f;
        float spread;
        float x;
        float y;

        offset.x = cosf(angle);
        offset.y = sinf(angle);
        if (offset.x > 0.5f || offset.x < -0.5f)
            offset.x *= 0.5f;
        spread = RandomRange(2.0f, state->charge + 4.2f);
        x = offset.x * spread * 0.5f;
        y = offset.y * spread * 0.5f;
        Scale(&up, x, (const VEC3 *)&aim->up);
        Cross(&side, &dir, (const VEC3 *)&aim->up);
        ScaleBy(&side, y);
        ScaleAddAdd(&shotDir, state->charge + 10.0f, &dir, &up, &side);
        Normalize(&shotDir);
        ShardGunShot_Spawn__FP4MobyPC4VEC3T1ffUib(self, &pos, &shotDir, state->charge + 10.0f, state->charge, level, 0);
    }
    state->shardCharge = 0.0f;
    state->charge = 0.0f;
}
