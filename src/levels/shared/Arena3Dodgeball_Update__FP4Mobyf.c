/* Arena3Dodgeball_Update__FP4Mobyf -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a dodgeball along its path and draws its ribbon. When it hits something
 * or is older than four seconds it bursts and disappears; a hit on a moby
 * damages it, and a kill counts for the skill point. For a ball that is too old
 * the search is skipped; its hit position is still worked out, with a distance
 * that was never set, and is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct RIBBON_Linear2DFlatGroup RIBBON_Linear2DFlatGroup;

typedef struct RIBBON_Linear2DPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 dir;                   /* 0x0C */
    float alpha;                /* 0x18 */
} RIBBON_Linear2DPoint;

typedef struct SOUND_ASSET_HANDLE {
    int bank, sound;
} SOUND_ASSET_HANDLE;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char dodgeballKills;   /* 0x08 */
} SkillPointTempData;

typedef struct Moby Moby;

typedef int (*DamageFunc)(Moby *self, float damage, int type, int strength, const VEC4 *pos,
                          const VEC4 *direction, Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;          /* 0x20 */
} MobyType;

typedef struct DodgeballState {
    Moby *owner;                /* 0x00 */
    void *vtable;               /* 0x04 */
    VEC3 velocity;              /* 0x08 */
    char ribbons[4];            /* 0x14 */
} DodgeballState;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44;
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    DodgeballState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int unk_0C;
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

extern SkillPointTempData g_skillPointTempData;
extern const SOUND_ASSET_HANDLE D_L14_003D5850;
extern float sqrtf(float x);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int follow, float range, unsigned char number, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void RIBBON_MoveEndpoint__FP24RIBBON_Linear2DFlatGroupPC20RIBBON_Linear2DPointfb(RIBBON_Linear2DFlatGroup *group, const RIBBON_Linear2DPoint *point, float distance, int force);

#define V3(v) ((VEC3 *)&(v))

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddAssign(VEC3 *out, const VEC3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Stores the unit vector and returns the old length. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *in)
{
    float length = sqrtf(LengthSquared(in));
    float scale;

    scale = 1.0f / length;
    Scale(out, in, scale);
    return length;
}

/* Looks for the first thing on the way of the ball, which its owner is not. */
static __inline__ int Hits(float *distance, CollSurfaceInfo *info, const VEC3 *pos, const VEC3 *dir, float length, const Moby *ignore)
{
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(distance, info, pos, dir, length, 0x28, 0, ignore, 0, 0);
}

void Arena3Dodgeball_Update__FP4Mobyf(Moby *self, float dt)
{
    DodgeballState *state = self->state;
    CollSurfaceInfo info;
    VEC3 dir;
    float distance;
    float length;
    int expired;

    self->timer += dt;
    expired = self->timer >= 4.0f;
    if (self->mode == 1) {
        self->mode = 0;
        return;
    }
    length = Normalize(&dir, &state->velocity);
    if (expired || Hits(&distance, &info, V3(self->pos), &dir, length, state->owner)) {
        VEC4 hit;

        AddScaled(V3(hit), V3(self->pos), &dir, distance);
        hit.w = 1.0f;
        if (!expired && info.type == 2) {
            DamageFunc damage = info.moby->type->damage;

            if (damage != 0 && damage(info.moby, 3.0f, 1, 1, &hit, &self->forward, self) == 3)
                g_skillPointTempData.dodgeballKills++;
        }
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xE, V3(self->pos));
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D5850, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        RIBBON_Linear2DPoint point;

        AddAssign(V3(self->pos), &state->velocity);
        Copy(&point.pos, V3(self->pos));
        Copy(&point.dir, V3(self->forward));
        point.alpha = 1.0f;
        RIBBON_MoveEndpoint__FP24RIBBON_Linear2DFlatGroupPC20RIBBON_Linear2DPointfb((RIBBON_Linear2DFlatGroup *)state->ribbons, &point, 0.0400000028f, 0);
    }
}
