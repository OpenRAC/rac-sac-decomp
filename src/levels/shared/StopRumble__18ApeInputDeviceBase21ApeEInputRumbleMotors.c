/* StopRumble__18ApeInputDeviceBase21ApeEInputRumbleMotors -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops one rumble motor by clearing its strength and its remaining time.
 */

typedef struct ApeInputDeviceBase {
    char pad_00[0x80];
    float rumbleStrength[2];    /* 0x80 */
    float rumbleTime[2];        /* 0x88 */
} ApeInputDeviceBase;

void StopRumble__18ApeInputDeviceBase21ApeEInputRumbleMotors(ApeInputDeviceBase *self, int motor)
{
    self->rumbleStrength[motor] = 0.0f;
    self->rumbleTime[motor] = 0.0f;
}
