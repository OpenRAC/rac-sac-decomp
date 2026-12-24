/* NAVMESH_IsValidPos__FPC8NavigatePC4VEC4bf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position lies on the navigation mesh of a navigating actor,
 * searching from the triangle the actor is in.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct NavMeshUserData {
    unsigned char mesh;         /* 0x00 */
    unsigned char triangle;     /* 0x01 */
} NavMeshUserData;

typedef struct Navigate {
    char pad_00[0x2C];
    NavMeshUserData *user;      /* 0x2C */
} Navigate;

extern int func_L01_042158(const VEC4 *pos, int meshIndex, int start);

int NAVMESH_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *nav, const VEC4 *position, int unk_2, float unk_3)
{
    NavMeshUserData *user = nav->user;

    return func_L01_042158(position, user->mesh, user->triangle) != 0xFF;
}
