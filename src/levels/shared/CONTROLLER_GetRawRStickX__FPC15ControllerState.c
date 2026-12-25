/* CONTROLLER_GetRawRStickX__FPC15ControllerState -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the horizontal position of the right stick in raw units, the
 * whole part of the value times 32767, or 0 without a controller state.
 */

typedef struct ControllerState {
    char pad_00[0x10];
    float leftX;                /* 0x10 */
    float leftY;                /* 0x14 */
    float rightX;               /* 0x18 */
    float rightY;               /* 0x1C */
} ControllerState;

int CONTROLLER_GetRawRStickX__FPC15ControllerState(const ControllerState *state)
{
    int value = state != 0 ? (int)state->rightX : 0;

    return value * 32767;
}
