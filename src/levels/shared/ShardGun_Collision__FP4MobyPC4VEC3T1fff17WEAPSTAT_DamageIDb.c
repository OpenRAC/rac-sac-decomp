/* ShardGun_Collision__FP4MobyPC4VEC3T1fff17WEAPSTAT_DamageIDb -- 3732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies one shard gun blast: full damage to the mobys right in front of the
 * muzzle, damage that falls off with the distance to those inside the cone,
 * and, with the gadget mod installed, a weaker blast around the gun's owner.
 * Returns the number of reflected shots that were spawned.
 *
 * As in the original code, the far end of the cone is computed and stored but never
 * read, the number of mobys found is tested again before the loops over them, and
 * damage modes 0 and 1 are tested although they give the same value as the default.
 */

typedef struct Moby Moby;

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

typedef int (*DamageFn)(float damage, Moby *target, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

typedef struct MobyClassData {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClassData;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClassData *data;            /* 0x10 */
    char pad_14[0xC];
    DamageFn damage;                /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x10];
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct ShardGunState {
    PLAYER *player;                 /* 0x00 */
    float charge;                   /* 0x04 */
} ShardGunState;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

typedef struct WeaponDamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} WeaponDamageInfo;

typedef struct SlowMotionDamageData {
    float field_00;
    float field_04;
    float field_08;
} SlowMotionDamageData;

/* A virtual method: the adjustment of the object and the function. */
typedef struct VirtualEntry {
    short delta;
    short index;
    void *(*func)(void *self);
} VirtualEntry;

typedef struct ArenaEnemy {
    char pad_00[4];
    VirtualEntry *vtable;           /* 0x04 */
} ArenaEnemy;

extern WeaponDamageInfo g_weaponstats_damageInfo[];
extern SlowMotionDamageData g_shardgun_slowMoDam[];
extern float D_L03_002D8190[];
extern VEC3 D_L03_002D8290;

extern float floorf(float x);
extern float ceilf(float x);
extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(void *player, unsigned int gadget, Moby *moby, int result);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized);
extern int ShardGun_ValidTarget__FP4Moby(Moby *moby);
extern int ShardGun_CheckLOS__FP4MobyPC4VEC3T1f(Moby *moby, const VEC3 *pos, const VEC3 *dir, float distance);
extern int ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(Moby *moby, const VEC3 *pos, const VEC3 *dir, float a, float b, float c, unsigned int level, int reflected);
extern void SlowMotionDamage__17ArenaStateMachinePC20SlowMotionDamageData(void *self, const SlowMotionDamageData *data);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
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

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

/* out = v * scale + base */
static __inline__ void ScaleAdd(VEC3 *out, float scale, const VEC3 *v, const VEC3 *base)
{
    float x = scale * v->x;
    float y = scale * v->y;
    float z = scale * v->z;

    out->x = x + base->x;
    out->y = y + base->y;
    out->z = z + base->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / sqrtf(LengthSquared(v));

    Scale(v, v, scale);
}

/* Normalizes a vector, or takes the fallback when it is almost zero; returns its length. */
static __inline__ float NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = LengthSquared(v);
    float length;

    if (lengthSquared < 1.0f / 1048576.0f) {
        Copy(v, fallback);
        return 0.0f;
    }
    length = sqrtf(lengthSquared);
    Scale(v, v, 1.0f / length);
    return length;
}

static __inline__ int IsNearZero(float x, float epsilon)
{
    return __builtin_fabsf(x) <= epsilon;
}

/* The larger of two values, by reference. */
static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

/* Moves a point down to the floor, when there is one within the height. */
static __inline__ void DropToFloor(VEC3 *point, float height)
{
    GU_ClampToFloor__FP4VEC3fPfb(point, height, 0, 1);
}

static __inline__ float AtLeast(float value, float minimum)
{
    return *Max(&value, &minimum);
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static __inline__ float GetDamage(int id)
{
    WeaponDamageInfo *info = &g_weaponstats_damageInfo[id];

    switch (info->mode) {
    case 0:
    case 1:
        return info->value;
    case 2:
        return info->value * 0.5f;
    default:
        return info->value;
    }
}

static __inline__ int DamageMoby(Moby *target, float damage, int id, VEC4 *pos, VEC4 *dir, Moby *source)
{
    DamageFn func = target->type->damage;
    const WeaponDamageInfo *info;

    if (func == 0)
        return -1;
    info = &g_weaponstats_damageInfo[id];
    return func(damage, target, info->type, info->strength, pos, dir, source);
}

static __inline__ int HitMoby(Moby *target, float damage, int id, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    VEC4 hitPos;
    VEC4 hitDir;

    SetPoint(&hitPos, pos);
    SetPoint(&hitDir, dir);
    return DamageMoby(target, damage, id, &hitPos, &hitDir, source);
}

static __inline__ ArenaEnemy *GetArenaEnemy(Moby *moby)
{
    ArenaEnemy *enemy = 0;

    if (moby->type->data->flags & 0x10000)
        enemy = (ArenaEnemy *)moby->state;
    return enemy;
}

static __inline__ void *GetStateMachine(ArenaEnemy *enemy)
{
    return enemy->vtable[6].func((char *)enemy + enemy->vtable[6].delta);
}

static __inline__ void ApplySlowMotion(ArenaEnemy *enemy, const SlowMotionDamageData *data)
{
    SlowMotionDamage__17ArenaStateMachinePC20SlowMotionDamageData(GetStateMachine(enemy), data);
}

static __inline__ void SlowDown(Moby *moby, unsigned int level)
{
    ArenaEnemy *enemy = GetArenaEnemy(moby);

    if (enemy != 0 && GetStateMachine(enemy) != 0) {
        SlowMotionDamageData data = g_shardgun_slowMoDam[level];

        ApplySlowMotion(enemy, &data);
    }
}

unsigned int ShardGun_Collision__FP4MobyPC4VEC3T1fff17WEAPSTAT_DamageIDb(Moby *self, const VEC3 *pos, const VEC3 *dir, float range, float width, float closeRange, int damageId, int doDamage)
{
    Moby *closeMobys[16];
    Moby *mobys[16];
    VEC3 center;
    ShardGunState *state = (ShardGunState *)self->state;
    PLAYER *player = state->player;
    unsigned int shots = 0;
    float baseDamage = GetDamage(damageId);
    unsigned char closeCount = 0;
    unsigned int chargeIndex = fptoui(floorf(state->charge));
    float chargeScale = D_L03_002D8190[chargeIndex];
    unsigned int level = GADGET_GetData__FUi(3)->level;

    /* Everything right in front of the muzzle takes the full damage. */
    {
        int count;
        int i;

        AddScaled(&center, pos, dir, 0.25f);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, &center, closeRange, 0x129, 0x101, 0x36, 1);
        for (i = 0; i < count; i++) {
            Moby *moby = mobys[i];

            closeMobys[closeCount++] = moby;
            if (ShardGun_ValidTarget__FP4Moby(moby)) {
                VEC3 target;
                VEC3 toTarget;
                float distance;

                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &target, 0, 0);
                Sub(&toTarget, &target, pos);
                distance = NormalizeOr(&toTarget, dir);
                if (distance != 0.0f && !ShardGun_CheckLOS__FP4MobyPC4VEC3T1f(moby, pos, &toTarget, distance))
                    continue;
                if (doDamage) {
                    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 3, moby, HitMoby(moby, baseDamage * chargeScale, damageId, &target, &toTarget, self));
                    SlowDown(moby, level);
                }
            }
        }
    }

    /* The mobys inside the cone take damage that falls off with the distance. */
    {
        int count;

        AddScaled(&center, pos, dir, -1.0f);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, &center, range, 0x129, 0x101, 0x36, 1);
        if (count > 0) {
            VEC3 side;
            VEC3 edge;
            VEC3 end;
            float maxAngle;
            int i;

            Cross(&side, dir, (VEC3 *)&player->moby->forward);
            ScaleBy(&side, width);
            ScaleAdd(&end, range, dir, pos);
            ScaleAdd(&edge, range, dir, &side);
            Normalize(&edge);
            maxAngle = VEC_AngleBetweenVectors__FPC4VEC3T0b(dir, &edge, 1);
            for (i = 0; i < count; i++) {
                Moby *moby = mobys[i];
                VEC3 target;
                VEC3 toTarget;
                float distance;
                float damage;
                float falloff;
                unsigned char nearZero;
                int found;
                unsigned int j;

                if (!ShardGun_ValidTarget__FP4Moby(moby))
                    continue;
                if (moby->pos.y < center.y - width || moby->pos.y > center.y + width)
                    continue;
                found = 0;
                for (j = 0; j < closeCount; j++) {
                    if (closeMobys[j] == moby) {
                        found = 1;
                        break;
                    }
                }
                if (found)
                    continue;
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &target, 0, 0);
                Sub(&toTarget, &target, &center);
                distance = NormalizeOr(&toTarget, dir);
                nearZero = IsNearZero(distance, 0.00001f);
                if (nearZero)
                    continue;
                if (__builtin_fabsf(VEC_AngleBetweenVectors__FPC4VEC3T0b(dir, &toTarget, 1)) > __builtin_fabsf(maxAngle))
                    continue;
                if (!ShardGun_CheckLOS__FP4MobyPC4VEC3T1f(moby, pos, &toTarget, distance))
                    continue;
                falloff = AtLeast(ceilf((1.0f - distance / range) * 4.0f), 1.0f) * 0.25f;
                falloff = falloff * 0.7f + 0.3f;
                damage = baseDamage * falloff * chargeScale;
                if (doDamage) {
                    int result;

                    if (shots < 5) {
                        if (ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(self, pos, &toTarget, distance, distance, 0.0f, level, 1))
                            shots++;
                    }
                    result = HitMoby(moby, damage, damageId, &target, &toTarget, self);
                    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 3, moby, result);
                    SlowDown(moby, level);
                }
            }
        }
    }

    /* The gadget mod adds a blast around the gun itself. */
    if (GADGET_IsModInstalled__FUiUi(3, 4)) {
        int count;

        Copy(&center, &self->pos);
        DropToFloor(&center, 4.0f);
        Add(&center, &center, &D_L03_002D8290);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, &center, 4.0f, 0x129, 0x101, 0x36, 1);
        if (count > 0) {
            int i;

            for (i = 0; i < count; i++) {
                Moby *moby = mobys[i];
                VEC3 target;
                VEC3 toTarget;
                float distance;
                float damage;
                float falloff;
                unsigned char nearZero;
                int found;
                unsigned int j;

                if (!ShardGun_ValidTarget__FP4Moby(moby))
                    continue;
                found = 0;
                for (j = 0; j < closeCount; j++) {
                    if (closeMobys[j] == moby) {
                        found = 1;
                        break;
                    }
                }
                if (found)
                    continue;
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &target, 0, 0);
                Sub(&toTarget, &target, &center);
                distance = NormalizeOr(&toTarget, (VEC3 *)&self->up);
                nearZero = IsNearZero(distance, 0.00001f);
                if (nearZero)
                    continue;
                falloff = AtLeast(ceilf((1.0f - distance / 4.0f) * 4.0f), 1.0f) * 0.25f;
                falloff = falloff * 0.7f + 0.3f;
                damage = baseDamage * falloff * chargeScale * 0.3f;
                if (doDamage) {
                    int result;

                    if (shots < 5) {
                        if (ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(self, pos, &toTarget, distance, distance, 0.0f, level, 1))
                            shots++;
                    }
                    result = HitMoby(moby, damage, damageId, &target, &toTarget, self);
                    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 3, moby, result);
                    SlowDown(moby, level);
                }
            }
        }
    }
    return shots;
}
