/* CONTROLLER_TranslateAnalogToDpad__Fff -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns an analog stick position into direction pad bits.
 */

enum {
    DPAD_LEFT = 1,
    DPAD_RIGHT = 2,
    DPAD_UP = 4,
    DPAD_DOWN = 8
};

unsigned int CONTROLLER_TranslateAnalogToDpad__Fff(float x, float y)
{
    unsigned int buttons = 0;

    if (x != 0.0f) {
        if (x > 0.0f) {
            buttons |= DPAD_RIGHT;
        } else {
            buttons |= DPAD_LEFT;
        }
    }
    if (y != 0.0f) {
        if (y > 0.0f) {
            buttons |= DPAD_DOWN;
        } else {
            buttons |= DPAD_UP;
        }
    }
    return buttons;
}
