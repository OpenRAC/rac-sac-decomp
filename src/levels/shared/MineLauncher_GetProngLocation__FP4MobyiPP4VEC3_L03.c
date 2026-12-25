/* MineLauncher_GetProngLocation__FP4MobyiPP4VEC3 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands out the address of the position of one of the three
 * prongs of the launcher.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct LauncherState {
    char pad_00[0x40];
    VEC3 prongs[3];                 /* 0x40 */
} LauncherState;

typedef struct Moby {
    char pad_00[0x58];
    LauncherState *state;           /* 0x58 */
} Moby;

void MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(Moby *moby, int prong, VEC3 **location)
{
    LauncherState *state = moby->state;

    *location = &state->prongs[prong];
}
