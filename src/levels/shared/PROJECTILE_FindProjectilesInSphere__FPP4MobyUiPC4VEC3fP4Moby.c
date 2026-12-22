/* PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists the projectiles, other than an ignored one, that are inside a sphere, up to
 * a maximum. Returns how many there are in the list.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x44];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

extern unsigned int D_L01_0026D0C8;
extern MobyType *D_L01_003B3238[];
extern int func_L01_138130(const Moby *moby, const Moby *ignored);

static __inline__ float Distance2(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

unsigned int PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(
    Moby **out, unsigned int max, const VEC3 *center, float radius, Moby *ignored)
{
    unsigned int found = 0;
    float radius2 = radius * radius;
    unsigned int i;

    for (i = 0; i < D_L01_0026D0C8; i++) {
        MobyType *type = D_L01_003B3238[i];
        Moby *end = type->mobys + type->count;
        Moby *moby;

        for (moby = type->mobys; moby != end; moby++) {
            if (func_L01_138130(moby, ignored) && Distance2(&moby->position, center) <= radius2) {
                out[found] = moby;
                found++;
                if (found == max)
                    return found;
            }
        }
    }
    return found;
}
