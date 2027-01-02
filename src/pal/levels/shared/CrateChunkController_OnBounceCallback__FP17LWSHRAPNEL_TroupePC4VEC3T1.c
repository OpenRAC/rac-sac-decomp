/* CrateChunkController_OnBounceCallback__FP17LWSHRAPNEL_TroupePC4VEC3T1 -- 68 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shrapnel bounce callback: records the first bounce that comes down fast enough.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct LWSHRAPNEL_Troupe LWSHRAPNEL_Troupe;

typedef struct CrateChunkController {
    char pad_000[0x314];
    int bounceState; /* 0x314 */
} CrateChunkController;

extern CrateChunkController g_crateChunkController;

void CrateChunkController_OnBounceCallback__FP17LWSHRAPNEL_TroupePC4VEC3T1(LWSHRAPNEL_Troupe *troupe, const VEC3 *position, const VEC3 *velocity)
{
    if (g_crateChunkController.bounceState == 0 && velocity->y < -8.0f * (1.0f / 50.0f)) {
        g_crateChunkController.bounceState = 2;
    }
}
