/* func_L01_0399C0 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrapnel bounce callback: records the first bounce that comes down fast enough.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct LWSHRAPNEL_Troupe LWSHRAPNEL_Troupe;

typedef struct BreakableState {
    char pad_000[0x154];
    int bounceState; /* 0x154 */
} BreakableState;

extern BreakableState g_breakable;

void func_L01_0399C0(LWSHRAPNEL_Troupe *troupe, const VEC3 *position, const VEC3 *velocity)
{
    if (g_breakable.bounceState == 0 && velocity->y < -0.13333334f) {
        g_breakable.bounceState = 1;
    }
}
