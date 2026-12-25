/* GetAnalogFromDigital__14ApeInputDeviceUi -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the pressure of each of the twelve buttons to full or none from the
 * digital button bits.
 */

typedef struct ApeInputDevice {
    char pad_00[0x2C];
    float pressure[12];                     /* 0x2C */
} ApeInputDevice;

void GetAnalogFromDigital__14ApeInputDeviceUi(ApeInputDevice *self, unsigned int buttons)
{
    self->pressure[0] = (buttons & 0x1) ? 1.0f : 0.0f;
    self->pressure[1] = (buttons & 0x2) ? 1.0f : 0.0f;
    self->pressure[2] = (buttons & 0x4) ? 1.0f : 0.0f;
    self->pressure[3] = (buttons & 0x8) ? 1.0f : 0.0f;
    self->pressure[4] = (buttons & 0x10) ? 1.0f : 0.0f;
    self->pressure[5] = (buttons & 0x20) ? 1.0f : 0.0f;
    self->pressure[6] = (buttons & 0x40) ? 1.0f : 0.0f;
    self->pressure[7] = (buttons & 0x80) ? 1.0f : 0.0f;
    self->pressure[8] = (buttons & 0x100) ? 1.0f : 0.0f;
    self->pressure[9] = (buttons & 0x200) ? 1.0f : 0.0f;
    self->pressure[10] = (buttons & 0x400) ? 1.0f : 0.0f;
    self->pressure[11] = (buttons & 0x800) ? 1.0f : 0.0f;
}
