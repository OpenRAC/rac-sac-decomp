/* CONTROLLER_GetButtonsPressedRightNow__FUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the held-button word when the given context is active, otherwise 0.
 */

typedef struct ControllerState {
    int buttons_00;          /* 0x00 */
    char pad_04[0x0C];
    float analog_x_10;       /* 0x10 */
    float analog_y_14;       /* 0x14 */
    char pad_18[8];
} ControllerState;

extern ControllerState D_FE_00140C68;

extern int CONTROLLER_CheckContextActive__FUi(unsigned int ctx);

int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int ctx)
{
    return CONTROLLER_CheckContextActive__FUi(ctx) ? D_FE_00140C68.buttons_00 : 0;
}
