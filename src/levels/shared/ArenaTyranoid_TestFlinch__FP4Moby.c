/* ArenaTyranoid_TestFlinch__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the first tyranoid that can flinch within five units of the given object do so.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct TyranoidParams {
    char pad_00[0x38];
    unsigned char canFlinch;        /* 0x38 */
} TyranoidParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    TyranoidParams *params;         /* 0x54 */
    char pad_58[0x28];
} Moby;

extern Moby *D_L03_002951C8;
extern Moby *D_L03_002951CC;

extern void ArenaTyranoid_AttemptFlinch__FP4Moby(Moby *moby);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void ArenaTyranoid_TestFlinch__FP4Moby(Moby *self)
{
    Moby *moby;

    for (moby = D_L03_002951C8; moby != D_L03_002951CC; moby++) {
        if (moby->params->canFlinch && DistanceSquaredXZ(&moby->pos, &self->pos) < 25.0f) {
            ArenaTyranoid_AttemptFlinch__FP4Moby(moby);
            return;
        }
    }
}
