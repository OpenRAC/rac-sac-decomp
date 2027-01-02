/* ShardGunShot_Update__FP4Mobyf -- 520 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a shard along its line until it hits something or reaches its range. In the mode
 * after that it counts a timer and removes the shard while the timer is at most 0.75; the
 * test looks inverted, but it is the one the original code makes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC3 forward;                   /* 0x20 */
    float forwardW;                 /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct ShardGunShotState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct RIBBON_Linear2DGroup {
    char pad_00[4];
} RIBBON_Linear2DGroup;

typedef struct ShardGunShotState {
    Moby *owner;                    /* 0x00 */
    char pad_04[4];
    float range;                    /* 0x08 */
    float distance;                 /* 0x0C */
    char pad_10[4];
    unsigned char unk_14;           /* 0x14 */
    char pad_15[3];
    RIBBON_Linear2DGroup ribbon;    /* 0x18 */
} ShardGunShotState;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit,
    CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int attributes, int a6,
    const Moby *ignore, unsigned int a8, unsigned int a9);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void ShardGunShot_HitTarget__FP4Moby(Moby *self);
extern void ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1(RIBBON_Linear2DGroup *ribbon,
    const VEC3 *pos, const VEC3 *dir);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a1, int a2, int a3);

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

/* The moby a reference names, or none when it is no longer active. */
static __inline__ Moby *GetActive(Moby *const *ref)
{
    return (*ref)->flags & 1 ? *ref : 0;
}

void ShardGunShot_Update__FP4Mobyf(Moby *self, float dt)
{
    ShardGunShotState *state = self->state;

    if (self->mode == 0) {
        int atEnd = state->distance >= state->range;
        CollSurfaceInfo info;
        VEC3 end;
        float hit = 0.0f;
        int attributes = 0x28;
        const Moby *ignore;

        if (!state->unk_14)
            attributes = 0x828;
        ignore = GetActive(&state->owner);

        if (atEnd || MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
                &hit, &info, &self->pos, &self->forward, 1.75f, attributes, 0, ignore, 0, 0)) {
            GadgetData *gun;
            unsigned int maxLevel;

            VEC_AddScaled(&end, &self->pos, &self->forward, hit);
            gun = GADGET_GetData__FUi(3);
            maxLevel = 3;
            KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(*Min(&gun->level, &maxLevel) + 7, &end);
            ShardGunShot_HitTarget__FP4Moby(self);
        } else {
            VEC_AddScaled(&self->pos, &self->pos, &self->forward, 1.75f);
            state->distance += 1.75f;
            ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1(&state->ribbon, &self->pos, &self->forward);
        }
    } else if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer <= 0.75f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
