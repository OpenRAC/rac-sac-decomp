/* VehicleObstacle_MakeValidPos__FP4VEC3 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a position out of the obstacles of its vehicle section and tells whether it had
 * to move.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos,
                                                                   int *section,
                                                                   struct Moby **sectionMoby);
extern int VehicleObstacle_MakeValidPos__FP4VEC3i(VEC3 *pos, int section);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int VehicleObstacle_MakeValidPos__FP4VEC3(VEC3 *pos)
{
    VEC3 valid;
    VEC3 start;
    VEC3 delta;
    int section;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&valid, pos, &section, 0);
    start = valid;
    if (VehicleObstacle_MakeValidPos__FP4VEC3i(&valid, section)) {
        Subtract(&delta, &valid, &start);
        Add(pos, pos, &delta);
        return 1;
    }
    return 0;
}
