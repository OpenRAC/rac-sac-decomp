/* PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a projectile, other than an ignored one, is inside a sphere.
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

int PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby(const VEC3 *center, float radius, Moby *ignored)
{
    float radius2 = radius * radius;
    unsigned int i;

    for (i = 0; i < D_L01_0026D0C8; i++) {
        MobyType *type = D_L01_003B3238[i];
        Moby *end = type->mobys + type->count;
        Moby *moby;

        for (moby = type->mobys; moby != end; moby++) {
            if (func_L01_138130(moby, ignored) && Distance2(&moby->position, center) <= radius2)
                return 1;
        }
    }
    return 0;
}
