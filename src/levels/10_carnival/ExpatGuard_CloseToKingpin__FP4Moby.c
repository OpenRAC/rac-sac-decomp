/* ExpatGuard_CloseToKingpin__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the guard is less than two units from the Kingpin or on duty with him.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct GuardData {
    char pad_00[0x24];
    Moby *kingpin;                  /* 0x24 */
} GuardData;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    GuardData *data;                /* 0x58 */
};

extern int ExpatGuard_WithKingpin__FP4Moby(Moby *moby);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

int ExpatGuard_CloseToKingpin__FP4Moby(Moby *moby)
{
    if (DistanceSquared(&moby->data->kingpin->pos, &moby->pos) < 4.0f)
        return 1;
    return ExpatGuard_WithKingpin__FP4Moby(moby) != 0;
}
