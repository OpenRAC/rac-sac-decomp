/* BOLTACTOR_GridRangeFromSphere__FP19BOLTACTOR_GridRangePC4VEC3f -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a centre position and radius into clamped grid cell bounds.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_151390.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BOLTACTOR_GridRange {
    int x0;     /* 0x0 */
    int z0;     /* 0x4 */
    int x1;     /* 0x8 */
    int z1;     /* 0xC */
} BOLTACTOR_GridRange;

struct BOLTACTOR_GridState {
    char pad000[0x1AB0];
    int width;      /* 0x1AB0 */
    int height;     /* 0x1AB4 */
    char pad1AB8[4];
    float originX;  /* 0x1ABC */
    char pad1AC0[4];
    float originZ;  /* 0x1AC4 */
};

extern struct BOLTACTOR_GridState g_boltActor;

static __inline__ int Clamp(int v, int max)
{
    v = v < max ? v : max;
    if (v < 0)
        v = 0;
    return v;
}

void BOLTACTOR_GridRangeFromSphere__FP19BOLTACTOR_GridRangePC4VEC3f(BOLTACTOR_GridRange *out, const VEC3 *pos, float r)
{
    float x;
    float z;

    x = pos->x - g_boltActor.originX;
    out->x0 = Clamp((int)((x - r) * 0.0625f), g_boltActor.width - 1);
    out->x1 = Clamp((int)((x + r) * 0.0625f), g_boltActor.width - 1);
    z = pos->z - g_boltActor.originZ;
    out->z0 = Clamp((int)((z - r) * 0.0625f), g_boltActor.height - 1);
    out->z1 = Clamp((int)((z + r) * 0.0625f), g_boltActor.height - 1);
}
