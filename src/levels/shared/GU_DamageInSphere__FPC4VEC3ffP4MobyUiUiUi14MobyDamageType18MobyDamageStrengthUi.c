/* GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every object within a radius of a point, except the source, and pushes
 * each away from the point. A group mask other than zero limits the objects hit.
 * Returns whether any object was hit; the answer of the damage function is not used.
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

struct Moby;

typedef int (*DamageHandler)(struct Moby *self, float damage, int type, int strength,
                             const VEC4 *pos, const VEC4 *dir, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageHandler damage;         /* 0x20 */
    char pad_24[0x27];
    unsigned char category;       /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                     /* 0x30 */
    char pad_3C[4];
    MobyType *type;               /* 0x40 */
    char pad_44[0x37];
    unsigned char breakGroup;     /* 0x7B */
} Moby;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags,
    int ignoreFlags, int category);
extern float sqrtf(float x);

static __inline__ int HasFlag(unsigned int flag, unsigned int mask)
{
    return (mask & flag) != 0;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float d = LengthSquared(v);

    if (!(d < 9.53674316e-07f)) {
        float s;

        d = sqrtf(d);
        s = length / d;
        v->x = v->x * s;
        v->y = v->y * s;
        v->z = v->z * s;
    }
}

int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *source, unsigned int formFlags,
    unsigned int typeFlags, unsigned int ignoreFlags, int type, int strength,
    unsigned int groups)
{
    Moby *found[32];
    VEC4 center;
    int hit = 0;
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        found, 32, pos, radius, formFlags, typeFlags, ignoreFlags, 1);
    center.w = 1.0f;
    center.x = pos->x;
    center.y = pos->y;
    center.z = pos->z;
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->damage != 0 && moby != source
            && (groups == 0 || HasFlag(1 << moby->breakGroup, groups))) {
            VEC4 dir;

            dir.w = 1.0f;
            Subtract((VEC3 *)&dir, &moby->pos, pos);
            SetLength((VEC3 *)&dir, 1.0f);
            moby->type->damage(moby, damage, type, strength, &center, &dir, source);
            hit = 1;
        }
    }
    return hit;
}
