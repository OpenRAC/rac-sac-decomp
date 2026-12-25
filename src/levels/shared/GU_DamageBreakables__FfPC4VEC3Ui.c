/* GU_DamageBreakables__FfPC4VEC3Ui -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the breakable objects below a point, down to a distance. Objects of a
 * break group are only hit when the mask holds their group. The answer of the
 * damage function is not used.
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

extern unsigned int MOBYCOLL_FindMobysWithDownRay__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float distance, int formFlags, int typeFlags,
    int ignoreFlags, int category);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

void GU_DamageBreakables__FfPC4VEC3Ui(float distance, const VEC3 *pos, unsigned int groups)
{
    Moby *found[16];
    VEC4 center;
    unsigned int count;
    unsigned int i;

    SetPoint(&center, pos);
    count = MOBYCOLL_FindMobysWithDownRay__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        found, 16, pos, distance, 0x69, 1, 0x30, 1);
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->damage != 0) {
            unsigned int group = moby->breakGroup;

            if (moby->type->category == 5 || group == 0 || (groups & (1 << group)) != 0)
                moby->type->damage(moby, 0.0f, 2, 0, &center, 0, 0);
        }
    }
}
