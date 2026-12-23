/* VehicleSection_MakeValidPos__FP4VEC3ffT0 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position out of the obstacles, into the bounds of its section and onto the
 * floor, by the same offset its collision position had to move.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

extern void VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos,
    int *group, Moby **section);
extern void VehicleObstacle_ClampOutsideObstacleBounds__FP4VEC3fi(VEC3 *pos, float radius, int group);
extern void VehicleSection_ClampInBound__FP4MobyP4VEC3f(Moby *section, VEC3 *pos, float radius);
extern int VehicleSection_ClampToFloorColPos__FP4VEC3fiT0(VEC3 *pos, float height, int group,
    VEC3 *normal);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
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

int VehicleSection_MakeValidPos__FP4VEC3ffT0(VEC3 *pos, float radius, float height, VEC3 *normal)
{
    VEC3 colPos;
    VEC3 start;
    VEC3 delta;
    int group;
    Moby *section;
    int valid;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&colPos, pos, &group, &section);
    start = colPos;
    VehicleObstacle_ClampOutsideObstacleBounds__FP4VEC3fi(&colPos, radius, group);
    VehicleSection_ClampInBound__FP4MobyP4VEC3f(section, &colPos, radius);
    valid = VehicleSection_ClampToFloorColPos__FP4VEC3fiT0(&colPos, height, group, normal);
    if (valid) {
        Sub(&delta, &colPos, &start);
        Add(pos, pos, &delta);
    }
    return valid;
}
