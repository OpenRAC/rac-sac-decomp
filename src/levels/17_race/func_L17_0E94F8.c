/* func_L17_0E94F8 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every object within range of a point, except the attacker itself and
 * two kinds of objects that are immune.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    void (*damage)(Moby *moby, float amount, int type, int strength,
                   const void *pos, const void *dir, Moby *source); /* +0x20 */
    char pad_24[0xC];
    unsigned int id;                  /* +0x30 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                   /* +0x40 */
};

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

void func_L17_0E94F8(Moby *self, const VEC3 *pos, float range)
{
    Moby *found[32];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, pos, range, 0x29, 1, 0xAE3E, 1);
    int i;

    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->damage != 0 && moby != self &&
            moby->type->id != 0x4A2302D2 && moby->type->id != 0xA8B877EB)
            moby->type->damage(moby, 5.0f, 0, 2, 0, 0, self);
    }
}
