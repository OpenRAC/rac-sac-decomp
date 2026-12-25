/* DamLawnmower_GetSuckPos__FP4VEC3 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point three units ahead of the active lawnmower, at its own
 * height; returns whether there is one.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x30 - 0x2C];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct MobyRef {
    Moby *moby;                 /* 0x00 */
} MobyRef;

extern MobyRef D_L27_0020B744;

extern int DamLawnmower_IsActive__Fv(void);

static __inline__ void PointAhead(VEC3 *out, const Moby *moby, float distance)
{
    out->x = moby->pos.x + moby->forward.x * distance;
    out->z = moby->pos.z + moby->forward.z * distance;
}

int DamLawnmower_GetSuckPos__FP4VEC3(VEC3 *out)
{
    if (!DamLawnmower_IsActive__Fv()) {
        return 0;
    }
    PointAhead(out, D_L27_0020B744.moby, 3.0f);
    out->y = D_L27_0020B744.moby->pos.y;
    return 1;
}
