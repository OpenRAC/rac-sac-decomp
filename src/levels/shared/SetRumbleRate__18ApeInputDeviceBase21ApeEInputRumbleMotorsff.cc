/* SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the strength of a rumble motor, limited to 0 .. 1, and the rate at which
 * it fades: over one frame without a duration, not at all for an endless one.
 */

typedef struct ApeInputDeviceBase {
    char pad_00[0x80];
    float rumble[2];                        /* 0x80 */
    float rumbleRate[2];                    /* 0x88 */
} ApeInputDeviceBase;

extern "C" float D_FE_0013056C;

static __inline__ float Clamp(float v, float lo, float hi)
{
    v = hi <? v;
    v = lo >? v;
    return v;
}

extern "C" void SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(ApeInputDeviceBase *self, int motor, float strength, float duration)
{
    self->rumble[motor] = Clamp(strength, 0.0f, 1.0f);
    if (duration <= 0.0f) {
        self->rumbleRate[motor] = -self->rumble[motor] * 60.0f;
    } else if (duration < D_FE_0013056C) {
        self->rumbleRate[motor] = -self->rumble[motor] / duration;
    } else {
        self->rumbleRate[motor] = 0.0f;
    }
}
