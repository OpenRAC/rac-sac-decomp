/* Map the device button mask to the engine button mask. */

struct ApeInputDevice;

unsigned int RemapButtons__14ApeInputDeviceUi(struct ApeInputDevice *device,
                                              unsigned int buttons)
{
    unsigned int primary = ((int)buttons >> 12) & 1;
    unsigned int mapped = primary | 2U;

    if ((buttons & 0x4000U) == 0)
        mapped = primary;
    if (buttons & 0x8000U)
        mapped |= 4;
    if (buttons & 0x2000U)
        mapped |= 8;
    if (buttons & 0x800U)
        mapped |= 0x4000U;
    if (buttons & 0x100U)
        mapped |= 0x8000U;
    mapped |= buttons & 0x10U;
    if (buttons & 0x40U)
        mapped |= 0x80U;
    if (buttons & 0x80U)
        mapped |= 0x20U;
    if (buttons & 0x20U)
        mapped |= 0x40U;
    if (buttons & 4U)
        mapped |= 0x100U;
    if (buttons & 8U)
        mapped |= 0x200U;
    if (buttons & 1U)
        mapped |= 0x400U;
    if (buttons & 2U)
        mapped |= 0x800U;
    if (buttons & 0x200U)
        mapped |= 0x1000U;
    if (buttons & 0x400U)
        mapped |= 0x2000U;
    return mapped;
}
