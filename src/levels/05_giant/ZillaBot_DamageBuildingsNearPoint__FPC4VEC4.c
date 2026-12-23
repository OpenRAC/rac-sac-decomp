/* ZillaBot_DamageBuildingsNearPoint__FPC4VEC4 -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby close to a point except the giant robot itself.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef void (*HitFn)(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;              /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;         /* 0x40 */
};

extern Moby *D_L05_00203554;
extern const VEC4 G_DownVector;
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);

void ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(const VEC4 *pos)
{
    Moby *mobys[16];
    unsigned int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, (const VEC3 *)pos, 4.0f, 0x69, 1, 0xFFFF, 1);
    unsigned int i;

    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];

        if (moby != D_L05_00203554 && moby->type->hit != 0) {
            moby->type->hit(moby, 1.0f, 0, 1, pos, &G_DownVector, D_L05_00203554);
        }
    }
}
