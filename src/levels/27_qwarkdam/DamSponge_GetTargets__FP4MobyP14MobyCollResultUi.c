/* DamSponge_GetTargets__FP4MobyP14MobyCollResultUi -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists the cactus pirates that an active sponge can attack, each with its squared
 * horizontal distance, and returns how many were found.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x3A];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

typedef struct MobyCollResult {
    Moby *moby;                     /* 0x00 */
    float distance;                 /* 0x04 */
} MobyCollResult;

extern MobyType *CactusPirate_GetType__Fv(void);
extern int CactusPirate_CanBeSpongeTarget__FP4Moby(Moby *moby);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

unsigned int DamSponge_GetTargets__FP4MobyP14MobyCollResultUi(Moby *self, MobyCollResult *results, unsigned int max)
{
    MobyType *type;
    unsigned int count;
    unsigned int i;

    if (self->mode != 1) {
        return 0;
    }
    type = CactusPirate_GetType__Fv();
    count = 0;
    for (i = 0; i < type->numMobys; i++) {
        Moby *moby = &type->mobys[i];

        if (CactusPirate_CanBeSpongeTarget__FP4Moby(moby)) {
            results[count].moby = moby;
            results[count].distance = DistanceSquaredXZ(&self->pos, &moby->pos);
            count++;
            if (count >= max) {
                break;
            }
        }
    }
    return count;
}
