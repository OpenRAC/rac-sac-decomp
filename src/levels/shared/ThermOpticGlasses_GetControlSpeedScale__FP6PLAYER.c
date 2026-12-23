/* ThermOpticGlasses_GetControlSpeedScale__FP6PLAYER -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how fast the player's aim moves while looking through the glasses:
 * the current field of view relative to the default one, or 1 when unset.
 */

typedef struct GlassesState {
    char pad_00[0x8];
    float fov;              /* 0x08 */
} GlassesState;

typedef struct Moby {
    char pad_00[0x58];
    GlassesState *state;   /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x3B4];
    Moby *headGadget;       /* 0x3B4 */
} PLAYER;

extern float CAMERA_GetDefaultFov__Fv(void);

float ThermOpticGlasses_GetControlSpeedScale__FP6PLAYER(PLAYER *player)
{
    GlassesState *state = player->headGadget->state;

    if (state->fov == 0.0f) {
        return 1.0f;
    }
    return state->fov / CAMERA_GetDefaultFov__Fv();
}
