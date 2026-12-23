/* CactusPirate_FindLeakTarget__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the pirate closest to the leak of this one that can plug it.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct LeakObject {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
} LeakObject;

typedef struct PirateParams {
    LeakObject *object;                 /* 0x00 */
} PirateParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x14];
    PirateParams *params;               /* 0x54 */
    char pad_58[0x28];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                        /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;              /* 0x3C */
} MobyType;

extern MobyType *D_L27_0020B4AC;
extern int CactusPirate_CanPlugLeak__FP4MobyT0(Moby *self, Moby *leak);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

Moby *CactusPirate_FindLeakTarget__FP4Moby(Moby *self)
{
    Moby *best = 0;
    float bestDistance = 100000.0f;
    unsigned int i;

    for (i = 0; i < D_L27_0020B4AC->numMobys; i++) {
        Moby *moby = &D_L27_0020B4AC->mobys[i];

        if (CactusPirate_CanPlugLeak__FP4MobyT0(moby, self)) {
            float distance = DistanceSquaredXZ(&self->params->object->pos, &moby->pos);

            if (distance < bestDistance) {
                best = moby;
                bestDistance = distance;
            }
        }
    }
    return best;
}
