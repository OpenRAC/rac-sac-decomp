/* HoloMonocle_GetControlSpeedScale__FP6PLAYER -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how fast the player's aim moves while looking through the monocle:
 * the current field of view relative to the default one, or 1 when unset.
 */

typedef struct MonocleState {
    char pad_00[0x4];
    float fov;              /* 0x04 */
} MonocleState;

typedef struct Moby {
    char pad_00[0x58];
    MonocleState *state;   /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x3B4];
    Moby *headGadget;       /* 0x3B4 */
} PLAYER;

extern float CAMERA_GetDefaultFov__Fv(void);

float HoloMonocle_GetControlSpeedScale__FP6PLAYER(PLAYER *player)
{
    MonocleState *state = player->headGadget->state;

    if (state->fov == 0.0f) {
        return 1.0f;
    }
    return state->fov / CAMERA_GetDefaultFov__Fv();
}
