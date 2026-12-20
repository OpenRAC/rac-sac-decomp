/* CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the controller context is active, translates the analog stick position
 * to d-pad bits and or-s them with the held-button word.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_087FC8.c.
 */

typedef struct ControllerState {
    int buttons_00;          /* 0x00 */
    char pad_04[0x0C];
    float analog_x_10;       /* 0x10 */
    float analog_y_14;       /* 0x14 */
} ControllerState;

extern ControllerState D_FE_00140C68;

extern int CONTROLLER_CheckContextActive__FUi(unsigned int ctx);
extern int CONTROLLER_TranslateAnalogToDpad__Fff(float x, float y);

int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int ctx)
{
    int dpad;

    if (!CONTROLLER_CheckContextActive__FUi(ctx)) {
        return 0;
    }
    dpad = CONTROLLER_TranslateAnalogToDpad__Fff(D_FE_00140C68.analog_x_10, D_FE_00140C68.analog_y_14);
    return D_FE_00140C68.buttons_00 | dpad;
}
