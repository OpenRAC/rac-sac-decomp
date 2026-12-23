/* CONTROLLER_GetButtonsPressed__FUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the buttons that went down this frame, or none when the given
 * controller context is not active.
 */

typedef struct ControllerState {
    unsigned int buttons;                   /* 0x00 */
    unsigned int previousButtons;           /* 0x04 */
} ControllerState;

extern ControllerState D_FE_00140C68;
extern int CONTROLLER_CheckContextActive__FUi(unsigned int ctx);

unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context)
{
    ControllerState *state = &D_FE_00140C68;

    return CONTROLLER_CheckContextActive__FUi(context)
        ? state->buttons & (state->buttons ^ state->previousButtons)
        : 0;
}
