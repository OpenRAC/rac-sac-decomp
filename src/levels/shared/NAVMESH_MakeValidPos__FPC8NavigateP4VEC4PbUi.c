/* NAVMESH_MakeValidPos__FPC8NavigateP4VEC4PbUi -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position to the nearest valid one for a navigating actor: inside its
 * boundary trigger, outside the obstacle triggers, on its mesh and on the floor.
 * Reports whether the position had to be moved.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct NavMesh {
    void *data[5];
} NavMesh;

typedef struct NavMeshUserData {
    unsigned char mesh;         /* 0x00 */
    unsigned char triangle;     /* 0x01 */
    unsigned char target;       /* 0x02 */
} NavMeshUserData;

typedef struct Navigate {
    char pad_00[0x10];
    void *boundary;             /* 0x10 */
    char pad_14[4];
    void *obstacles;            /* 0x18 */
    char pad_1C[0x10];
    NavMeshUserData *user;      /* 0x2C */
    char pad_30;
    unsigned char moveType;     /* 0x31 */
} Navigate;

extern NavMesh *D_L01_0031C588;
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const void *trigger, VEC4 *point);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const void *collection, VEC4 *point);
extern int func_L01_041898(NavMesh *mesh, VEC4 *point, unsigned int triangle, unsigned char *moved);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ int IsSnapping(unsigned int flags)
{
    return !(flags & 1);
}

int NAVMESH_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *position,
                                                 unsigned char *moved, unsigned int flags)
{
    NavMeshUserData *user = nav->user;
    int triangle;

    if (nav->boundary != 0) {
        if (!(unsigned char)TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(nav->boundary, position)) {
            if (moved != 0) {
                *moved = 1;
            }
        }
    }
    if (nav->obstacles != 0 && !(flags & 2)) {
        if (TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(nav->obstacles, position)) {
            if (moved != 0) {
                *moved = 1;
            }
        }
    }
    triangle = func_L01_041898(&D_L01_0031C588[user->mesh], position, user->triangle, moved);
    if (flags & 4) {
        user->triangle = triangle;
    }
    if (flags & 8) {
        user->target = triangle;
    }
    if (IsSnapping(flags) && nav->moveType != 3) {
        return (unsigned char)GU_ClampToFloor__FP4VEC3fPfb(position, 0.26f, 0, 1);
    }
    return 1;
}
