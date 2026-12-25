/* GadgetBotWheel_GetDir__FP4MobyP4VEC3 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the direction in which a wheel rolls: across its axle, level with the
 * ground.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
} Moby;

extern const VEC3 G_UpVector;

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void GadgetBotWheel_GetDir__FP4MobyP4VEC3(Moby *moby, VEC3 *dir)
{
    Cross(dir, &moby->right, &G_UpVector);
}
