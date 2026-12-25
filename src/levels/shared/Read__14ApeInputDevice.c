/* Read__14ApeInputDevice -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pad: whether it is connected, its remapped buttons and the four stick
 * axes, scaled to -1..1 outside a dead zone; then the common part of the base.
 */

typedef struct ShellPad {
    char pad_000[0x100];
    unsigned int buttons;                   /* 0x100 */
    char pad_104[0x34];
    signed char sticks[4];                  /* 0x138 */
} ShellPad;

typedef struct ApeInputDevice {
    int flags;                              /* 0x00 */
    char pad_04[8];
    unsigned int buttons;                   /* 0x0C */
    char pad_10[0x0C];
    float sticks[4];                        /* 0x1C */
    char pad_2C[0x70];
    ShellPad *port;                         /* 0x9C */
} ApeInputDevice;

extern int shellPadRead(ShellPad *port);
extern unsigned int RemapButtons__14ApeInputDeviceUi(ApeInputDevice *self, unsigned int buttons);
extern void GetAnalogFromDigital__14ApeInputDeviceUi(ApeInputDevice *self, unsigned int buttons);
extern void Read__18ApeInputDeviceBase(ApeInputDevice *self);

static __inline__ float ScaleStick(int value, int deadZone)
{
    if (value > deadZone) return (float)(value - deadZone) / 115.0f;
    if (value < -deadZone) return ((float)(value + deadZone) + 1.0f) / 115.0f;
    return 0.0f;
}

void Read__14ApeInputDevice(ApeInputDevice *self)
{
    if (shellPadRead(self->port) == 0) {
        self->flags &= ~1;
    } else {
        self->flags |= 1;
        self->buttons = RemapButtons__14ApeInputDeviceUi(self, self->port->buttons);
        GetAnalogFromDigital__14ApeInputDeviceUi(self, self->buttons);
        self->sticks[0] = ScaleStick(self->port->sticks[0], 12);
        self->sticks[1] = ScaleStick(self->port->sticks[1], 12);
        self->sticks[2] = ScaleStick(self->port->sticks[2], 12);
        self->sticks[3] = ScaleStick(self->port->sticks[3], 12);
    }
    Read__18ApeInputDeviceBase(self);
}
