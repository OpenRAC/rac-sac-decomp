/* Lvl04TrashCan_IsPosNearLastHitCan__FPC4VEC3f -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position lies within the given horizontal distance of the
 * trash can that was hit last.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                        /* 0x30 */
} Moby;

extern Moby *D_L10_0026E69C;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Lvl04TrashCan_IsPosNearLastHitCan__FPC4VEC3f(const VEC3 *pos, float radius)
{
    VEC3 can;
    float dx;
    float dz;

    if (D_L10_0026E69C == 0) {
        return 0;
    }
    CopyVec3(&can, &D_L10_0026E69C->pos);
    dx = pos->x - can.x;
    dz = pos->z - can.z;
    return dx * dx + dz * dz <= radius * radius;
}
