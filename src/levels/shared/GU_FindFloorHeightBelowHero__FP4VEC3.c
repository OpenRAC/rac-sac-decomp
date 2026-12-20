/* GU_FindFloorHeightBelowHero__FP4VEC3 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the active player's floor point into the given vector when one is
 * passed, and returns the player's floor height.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER {
    char pad_000[0x1D8];
    float floorHeight;              /* 0x1D8 */
    char pad_1DC[0x6C];
    VEC3 floorPoint;                /* 0x248 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

float GU_FindFloorHeightBelowHero__FP4VEC3(VEC3 *out)
{
    if (out) {
        VEC3 *point = &g_pActivePlayer->floorPoint;

        out->x = point->x;
        out->y = point->y;
        out->z = point->z;
    }
    return g_pActivePlayer->floorHeight;
}
