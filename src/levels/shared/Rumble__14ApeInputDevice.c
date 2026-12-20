/* Rumble__14ApeInputDevice -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base rumble update, then sends the two stored rumble rates to the
 * pad as motor strengths.
 */

typedef struct ApeInputDevice {
    char pad_00[0x80];
    float rate_small;            /* 0x80 */
    float rate_large;            /* 0x84 */
    char pad_88[0x14];
    int pad_handle;              /* 0x9C */
} ApeInputDevice;

extern void Rumble__18ApeInputDeviceBase(ApeInputDevice *self);
extern void shellPadSetMotors(int pad, int small_motor, int large_motor);

void Rumble__14ApeInputDevice(ApeInputDevice *self)
{
    Rumble__18ApeInputDeviceBase(self);
    shellPadSetMotors(self->pad_handle,
                      (int)(self->rate_small * 2.0f),
                      (int)(self->rate_large * 255.0f));
}
