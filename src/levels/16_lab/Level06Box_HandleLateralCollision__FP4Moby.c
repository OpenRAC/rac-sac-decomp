/* Level06Box_HandleLateralCollision__FP4Moby -- 2776 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a sliding box out of the walls it runs into, stopping it and playing the
 * impact sound, then damages and destroys the creatures the box runs over.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    void *prims;                    /* 0x0C */
    void *unk_10;                   /* 0x10 */
    void *mesh;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x18];
    void *unk_20;                   /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char unk_4B;           /* 0x4B */
} MobyType;

typedef struct Level06Box {
    char pad_00[0xC];
    unsigned short gridFlags;       /* 0x0C */
    char pad_0E[0x1AA];
    VEC3 velocity;                  /* 0x1B8 */
    char pad_1C4[4];
    unsigned char size;             /* 0x1C8 */
    unsigned char sliding;          /* 0x1C9 */
} Level06Box;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    Level06Box *box;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned int surface;           /* 0x0C */
    void *owner;                    /* 0x10 */
    int kind;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char amoeboidsCrushed; /* 0x09 */
    char pad_0A[3];
    unsigned char unk_0D;           /* 0x0D */
} SkillPointTempData;

typedef struct SoundHandle SoundHandle;

extern const float D_L16_002B95D0[];
extern const float D_L16_002B95E0[];
extern const float D_L16_002B95F0[];
extern const unsigned int D_L16_002B9610[];
extern const SoundHandle D_L16_003BC850;
extern VEC3 G_ZeroVector;
extern SkillPointTempData g_skillPointTempData;

extern float sqrtf(float x);
extern float Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib(
    VEC3 *outPos, CollSurfaceInfo *outInfo, const VEC3 *center, const VEC3 *extents, float radius,
    int include, int exclude, int filter, int flags, unsigned int layers, unsigned char testWorld);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound,
    float volume, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(Moby **results, int max, const VEC3 *center,
    const VEC3 *extents, int include, int exclude, int layers);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int source,
    unsigned int damage, VEC3 *direction, VEC3 *position, Moby *attacker);
extern void AmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern void Amoeboid_Explode__FP4Moby(Moby *moby);
extern void BoltThief_DestroyMoby__FP4Mobyb(Moby *moby, int a);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void Vec2Set(VEC2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static __inline__ void VecSet(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VecCopy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void VecAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VecSub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The lateral helpers leave the height alone. */
static __inline__ void LateralCopy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->z = a->z;
}

static __inline__ void LateralAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->z = a->z + b->z;
}

static __inline__ void VecNegate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void VecScale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    VecScale(v, scale);
    return length;
}

/* An offset on the ground plane keeps the world z in y. */
static __inline__ void Vec2Scale(VEC3 *out, const VEC2 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
}

/* Takes the three floats of a vector; like Vec2Scale it puts the world z in y. */
static __inline__ void LateralScale(VEC3 *out, const float *a, float scale)
{
    out->x = scale * a[0];
    out->y = scale * a[2];
}

/* Squared distance between two points seen from above. */
static __inline__ float LateralDistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return __builtin_fabsf(a - b) <= tolerance;
}

#define NearlyEqual(a, b) ((unsigned char)IsNear(a, b, 1e-5f))

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

/* True when the damage went through; 0 and -1 both mean that it did not. */
static __inline__ unsigned char DamageMoby(Moby *moby, unsigned int damage, VEC3 *direction,
                                           VEC3 *position, Moby *attacker)
{
    int result = ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(moby, 0x1BC76FC1, damage, direction,
                                                              position, attacker);
    Bool8 hurt;

    hurt.value = 0;
    if (result != 0) {
        hurt.value = result != -1;
    }
    return hurt.value;
}

static __inline__ void CountCrushedAmoeboid(void)
{
    SkillPointTempData *data = &g_skillPointTempData;

    if (data->unk_0D > 0 && data->unk_0D < 0x40) {
        data->amoeboidsCrushed++;
    }
}

void Level06Box_HandleLateralCollision__FP4Moby(Moby *self)
{
    Level06Box *box = self->box;
    VEC3 hitPos;
    VEC3 center;
    VEC3 extents;
    VEC3 boxMin;
    VEC3 boxMax;
    CollSurfaceInfo info;

    VecCopy(&center, &self->pos);
    LateralAdd(&center, &center, &box->velocity);
    center.y += D_L16_002B95E0[box->size];
    VecSet(&extents, D_L16_002B95D0[box->size] + 0.002f, D_L16_002B95E0[box->size],
           D_L16_002B95D0[box->size] + 0.002f);
    VecSub(&boxMin, &center, &extents);
    VecAdd(&boxMax, &center, &extents);
    box->gridFlags = 8;

    {
        float radius = D_L16_002B95F0[box->size] + 0.002f + 0.2f;
        float hitRadius = Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib(
            &hitPos, &info, &center, &extents, radius, 0x82E, 0, 0, 0, 0, 1);
        if (!NearlyEqual(hitRadius, radius)) {
            VEC3 push;
            float distance = sqrtf(LateralDistanceSq(&hitPos, &center));

            if (NearlyEqual(info.normal.x, 1.0f) || NearlyEqual(info.normal.x, -1.0f)) {
                LateralScale(&push, &info.normal.x, extents.x + 0.002f - distance);
                box->velocity.x = 0.0f;
            } else if (NearlyEqual(info.normal.z, 1.0f) || NearlyEqual(info.normal.z, -1.0f)) {
                LateralScale(&push, &info.normal.x, extents.z + 0.002f - distance);
                box->velocity.z = 0.0f;
            } else {
                VEC2 dir;

                if (__builtin_fabsf(info.normal.x) > __builtin_fabsf(info.normal.z)) {
                    if (info.normal.x > 0.0f) {
                        Vec2Set(&dir, 1.0f, 0.0f);
                    } else {
                        Vec2Set(&dir, -1.0f, 0.0f);
                    }
                    Vec2Scale(&push, &dir, extents.x + 0.002f - distance);
                    box->velocity.x = 0.0f;
                } else {
                    if (info.normal.z > 0.0f) {
                        Vec2Set(&dir, 0.0f, 1.0f);
                    } else {
                        Vec2Set(&dir, 0.0f, -1.0f);
                    }
                    Vec2Scale(&push, &dir, extents.z + 0.002f - distance);
                    box->velocity.z = 0.0f;
                }
            }
            center.x += push.x;
            center.z += push.y;
            LateralCopy(&self->pos, &center);

            radius = D_L16_002B95F0[box->size] + 0.002f + 0.2f;
            hitRadius = Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib(
                &hitPos, &info, &center, &extents, radius, 0x82E, 0, 0, 0, 0, 1);
            if (!NearlyEqual(hitRadius, radius)) {
                distance = sqrtf(LateralDistanceSq(&hitPos, &center));
                if (NearlyEqual(info.normal.x, 1.0f) || NearlyEqual(info.normal.x, -1.0f)) {
                    LateralScale(&push, &info.normal.x, extents.x + 0.002f - distance);
                } else if (NearlyEqual(info.normal.z, 1.0f) || NearlyEqual(info.normal.z, -1.0f)) {
                    LateralScale(&push, &info.normal.x, extents.z + 0.002f - distance);
                } else {
                    VEC2 dir;

                    if (__builtin_fabsf(info.normal.x) > __builtin_fabsf(info.normal.z)) {
                        if (info.normal.x > 0.0f) {
                            Vec2Set(&dir, 1.0f, 0.0f);
                        } else {
                            Vec2Set(&dir, -1.0f, 0.0f);
                        }
                        Vec2Scale(&push, &dir, extents.x + 0.002f - distance);
                        box->velocity.x = 0.0f;
                    } else {
                        if (info.normal.z > 0.0f) {
                            Vec2Set(&dir, 0.0f, 1.0f);
                        } else {
                            Vec2Set(&dir, 0.0f, -1.0f);
                        }
                        Vec2Scale(&push, &dir, extents.z + 0.002f - distance);
                        box->velocity.z = 0.0f;
                    }
                }
                box->sliding = 0;
                LateralCopy(&box->velocity, &G_ZeroVector);
                center.x += push.x;
                center.z += push.y;
                LateralCopy(&self->pos, &center);
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BC850, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
    }

    {
        Moby *mobys[24];
        MobyForm *form = &self->type->forms[self->form];
        unsigned int flags = (self->flags & 0x1420) | 1;
        unsigned int gridFlags = form->prims != 0 ? flags | 0x80 : flags;
        int count;
        int i;

        if (form->unk_10 != 0) {
            gridFlags |= 0x100;
        }
        if (form->mesh != 0) {
            gridFlags |= 0x200;
        }
        if (self->type->unk_4B == 1) {
            gridFlags |= 0x800;
        }
        if ((self->flags >> 3) & 1) {
            gridFlags |= 0x400;
        }
        box->gridFlags = gridFlags;

        VecCopy(&center, &self->pos);
        center.y += D_L16_002B95E0[box->size] + 0.002f;
        VecAdd(&center, &center, &box->velocity);
        VecSet(&extents, D_L16_002B95D0[box->size], D_L16_002B95E0[box->size], D_L16_002B95D0[box->size]);
        count = MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(mobys, 24, &center, &extents, 9, 1, 0xFFFF);
        if (count <= 0) {
            return;
        }
        for (i = 0; i < count; i++) {
            if (mobys[i] != self && mobys[i]->type->id != 0x9B5CFBD6 && mobys[i]->type->unk_20 != 0) {
                VEC3 direction;

                VecSub(&direction, &mobys[i]->pos, &self->pos);
                if (Normalize(&direction) < 0.0009765625f) {
                    VecNegate(&direction, &mobys[i]->up);
                }
                if (DamageMoby(mobys[i], D_L16_002B9610[box->size], &direction, &self->pos, self)) {
                    mobys[i]->flags |= 8;
                    if (mobys[i]->type->id == 0xFD30C5D1) {
                        AmoeboidSmall_Explode__FP4Moby(mobys[i]);
                        CountCrushedAmoeboid();
                    } else if (mobys[i]->type->id == 0xD1054DAD) {
                        Amoeboid_Explode__FP4Moby(mobys[i]);
                        CountCrushedAmoeboid();
                    } else if (mobys[i]->type->id == 0x0CAD4AF1) {
                        BoltThief_DestroyMoby__FP4Mobyb(mobys[i], 1);
                    } else {
                        MOBY_DestroyMoby__FP4MobybN21(mobys[i], 1, 1, 1);
                    }
                }
            }
        }
    }
}
