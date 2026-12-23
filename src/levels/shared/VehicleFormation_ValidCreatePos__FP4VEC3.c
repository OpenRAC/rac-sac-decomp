/* VehicleFormation_ValidCreatePos__FP4VEC3 -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position to where a vehicle can be created and tells whether it is usable:
 * there is a floor and it is not too far above the player.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct PlayerRef {
    Moby *moby;                     /* 0x00 */
} PlayerRef;

extern PlayerRef g_cvPMoby;

extern void VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos,
    int *group, Moby **section);
extern int VehicleObstacle_MakeValidPos__FP4VEC3i(VEC3 *pos, int group);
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

int VehicleFormation_ValidCreatePos__FP4VEC3(VEC3 *pos)
{
    VEC3 normal;
    VEC3 colPos;
    VEC3 start;
    VEC3 delta;
    int group;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&colPos, pos, &group, 0);
    start = colPos;
    if (VehicleObstacle_MakeValidPos__FP4VEC3i(&colPos, group)
        && !VehicleSection_ClampToFloorColPos__FP4VEC3fiT0(&colPos, 4.0f, group, &normal)) {
        return 0;
    }
    Sub(&delta, &colPos, &start);
    Add(pos, pos, &delta);
    if (g_cvPMoby.moby->pos.z - 6.0f < pos->z) {
        return 0;
    }
    return 1;
}
