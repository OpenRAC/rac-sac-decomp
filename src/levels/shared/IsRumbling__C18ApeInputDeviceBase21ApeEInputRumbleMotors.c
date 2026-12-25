/* IsRumbling__C18ApeInputDeviceBase21ApeEInputRumbleMotors -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the rumble of a motor is fading: its rate is above zero and the
 * change of that rate over time is negative.
 */

typedef struct ApeInputDeviceBase {
    char pad_00[0x80];
    float rumbleRate[2];                    /* 0x80 */
    float rumbleChange[2];                  /* 0x88 */
} ApeInputDeviceBase;

int IsRumbling__C18ApeInputDeviceBase21ApeEInputRumbleMotors(const ApeInputDeviceBase *self, int motor)
{
    return self->rumbleChange[motor] < 0.0f && self->rumbleRate[motor] > 0.0f;
}
