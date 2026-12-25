/* DamOilSpill_DamageInSphereArray__FP6SphereUcfP4MobyUiUiUi14MobyDamageType18MobyDamageStrength -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every vehicle on the ground that touches one of the spheres of an oil
 * spill, except the one that left the spill. Returns whether any was hit.
 * The result of each damage call is not used.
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

typedef struct Sphere {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct OilSpillState {
    Sphere spheres[3];              /* 0x00 */
    struct Moby *creator;           /* 0x30 */
    VEC3 lastPos;                   /* 0x34 */
} OilSpillState;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *self, float amount, int type, int strength,
                   const VEC4 *pos, const VEC4 *dir, struct Moby *source);  /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
    char pad_5C[0x1F];
    unsigned char group;            /* 0x7B */
} Moby;

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(
    Moby **out, int max, const Sphere *spheres, int count, int a, int b, int mask, int category);
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern int DamOilSpill_VehicleIsOnGround__FPC4Moby(const Moby *moby);

static __inline__ void CopyVector(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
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

int DamOilSpill_DamageInSphereArray__FP6SphereUcfP4MobyUiUiUi14MobyDamageType18MobyDamageStrength(
    Sphere *spheres, unsigned char count, float damage, Moby *self, unsigned int include,
    unsigned int exclude, unsigned int mask, int type, int strength)
{
    OilSpillState *state = self->state;
    Moby *mobys[32];
    VEC4 pos;
    int hit = 0;
    int found;
    int i;

    found = MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(
        mobys, 32, spheres, count, include, exclude, mask, 1);
    pos.w = 1.0f;
    CopyVector(&pos, &self->pos);
    for (i = 0; i < found; i++) {
        Moby *moby = mobys[i];

        if (VehicleSection_IsGroupCollidable__Fi(moby->group) && moby->type->damage != 0 && moby != self
            && DamOilSpill_VehicleIsOnGround__FPC4Moby(moby) && moby != state->creator) {
            VEC4 dir;

            dir.w = 1.0f;
            Subtract(&dir, &moby->pos, &self->pos);
            Normalize(&dir);
            moby->type->damage(moby, damage, type, strength, &pos, &dir, self);
            hit = 1;
        }
    }
    return hit;
}
