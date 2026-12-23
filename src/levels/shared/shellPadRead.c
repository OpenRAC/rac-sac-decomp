/* shellPadRead -- 1412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Polls one controller: steps its set-up (mode, actuators, pressure keys), then
 * reads the buttons, both sticks and the pressure values.  Returns how far the
 * controller is set up, zero when nothing could be read.
 */

typedef struct ShellPad {
    unsigned char dma[0x100];       /* 0x000 */
    int held;                       /* 0x100 */
    int everHeld;                   /* 0x104 */
    int toggled;                    /* 0x108 */
    int prevToggled;                /* 0x10C */
    int toggleChange;               /* 0x110 */
    int prevHeld;                   /* 0x114 */
    int port;                       /* 0x118 */
    int slot;                       /* 0x11C */
    unsigned short buttons;         /* 0x120 */
    char pad_122[2];
    int phase;                      /* 0x124 */
    int modeId;                     /* 0x128 */
    int level;                      /* 0x12C */
    int deadZone;                   /* 0x130 */
    int reads;                      /* 0x134 */
    unsigned char stick[4];         /* 0x138 */
    unsigned char lastStick[4];     /* 0x13C */
    short stickChange[4];           /* 0x140 */
    short pressureChange[12];       /* 0x148 */
    unsigned char pressure[12];     /* 0x160 */
    unsigned char lastPressure[12]; /* 0x16C */
    unsigned char motors[6];        /* 0x178 */
    unsigned char motorAlign[6];    /* 0x17E */
} ShellPad;

extern int abs(int value);
extern int scePadGetState(int port, int slot);
extern int scePadGetReqState(int port, int slot);
extern int scePadInfoMode(int port, int slot, int term, int offset);
extern int scePadSetMainMode(int port, int slot, int offset, int lock);
extern int scePadInfoAct(int port, int slot, int actuator, int term);
extern int scePadSetActAlign(int port, int slot, const unsigned char *data);
extern int scePadInfoPressMode(int port, int slot);
extern int scePadEnterPressMode(int port, int slot);
extern int scePadRead(int port, int slot, unsigned char *data);
extern void Warn__6ApeLogPCce(void *self, const char *format, ...);
extern const char D_FE_00132118[];
extern const char D_FE_00132148[];

int shellPadRead(ShellPad *self)
{
    unsigned char data[32];
    int rightX = 0;
    int rightY = 0;
    int leftX = 0;
    int leftY = 0;
    int ready = 0;
    int lastModeId = self->modeId;
    int state;
    int mode;
    int extended;
    int pressed;
    unsigned short buttons;
    int i;

    self->reads++;
    state = scePadGetState(self->port, self->slot);
    if (state == 0 || state == 7) {
        self->phase = 0;
        self->level = 0;
    }

    switch (self->phase) {
    case 0:
        if (state != 6 && state != 2)
            break;
        mode = scePadInfoMode(self->port, self->slot, 1, 0);
        if (mode == 0)
            break;
        extended = scePadInfoMode(self->port, self->slot, 2, 0);
        if (extended > 0)
            mode = extended;
        switch (mode) {
        default:
            self->phase = 99;
            break;
        case 4:
            self->phase = 40;
            break;
        case 7:
            self->phase = 70;
            break;
        }
        break;
    case 40:
        if (scePadInfoMode(self->port, self->slot, 2, 0) == 0) {
            self->level = 1;
            self->phase = 99;
            break;
        }
        self->phase++;
    case 41:
        if (scePadSetMainMode(self->port, self->slot, 1, 3) == 1)
            self->phase++;
        break;
    case 42:
        if (scePadGetReqState(self->port, self->slot) == 1)
            self->phase--;
        if (scePadGetReqState(self->port, self->slot) == 0)
            self->phase = 0;
        break;
    case 70:
        if (scePadInfoAct(self->port, self->slot, -1, 0) == 0) {
            self->phase = 99;
            break;
        }
        if (scePadSetActAlign(self->port, self->slot, self->motorAlign) == 0) {
            Warn__6ApeLogPCce(0, D_FE_00132118);
            break;
        }
        self->phase++;
        if (scePadGetReqState(self->port, self->slot) != 2)
            Warn__6ApeLogPCce(0, D_FE_00132148);
        break;
    case 71:
        if (scePadGetReqState(self->port, self->slot) == 1)
            self->phase--;
        if (scePadGetReqState(self->port, self->slot) == 0)
            self->phase++;
        break;
    case 72:
        if (scePadInfoPressMode(self->port, self->slot) == 1) {
            self->phase = 76;
            break;
        }
        self->level = 2;
        self->phase = 99;
        break;
    case 76:
        if (scePadEnterPressMode(self->port, self->slot) == 1)
            self->phase++;
        break;
    case 77:
        if (scePadGetReqState(self->port, self->slot) == 1)
            self->phase--;
        if (scePadGetReqState(self->port, self->slot) == 0) {
            self->phase = 99;
            self->level = 3;
        }
        break;
    default:
        ready = 1;
        break;
    }

    if (state != 6 && state != 2) {
        self->stick[0] = rightX;
        self->stick[1] = rightY;
        self->stick[2] = leftX;
        self->stick[3] = leftY;
        return 0;
    }

    if (self->level != 0) {
        self->prevHeld = self->held;
        if (scePadRead(self->port, self->slot, data) == 0)
            return 0;
        buttons = ~((data[2] << 8) | data[3]);
        pressed = buttons & ~self->buttons;
        self->buttons = buttons;
        self->held = self->buttons;
        self->everHeld |= self->held;
        self->prevToggled = self->toggled;
        self->toggled = pressed ^ self->toggled;
        self->toggleChange = self->toggled ^ self->prevToggled;
    }
    if (self->level >= 2) {
        rightX = data[6] - 128;
        rightY = data[7] - 128;
        leftX = data[4] - 128;
        leftY = data[5] - 128;
        self->stickChange[0] = rightX - (signed char)self->lastStick[0];
        self->stickChange[1] = rightY - (signed char)self->lastStick[1];
        self->stickChange[2] = leftX - (signed char)self->lastStick[2];
        self->stickChange[3] = leftY - (signed char)self->lastStick[3];
        self->lastStick[0] = rightX;
        self->lastStick[1] = rightY;
        self->lastStick[2] = leftX;
        self->lastStick[3] = leftY;
        if (abs(rightX) < self->deadZone)
            rightX = 0;
        if (abs(rightY) < self->deadZone)
            rightY = 0;
        if (abs(leftX) < self->deadZone)
            leftX = 0;
        if (abs(leftY) < self->deadZone)
            leftY = 0;
    }
    self->stick[0] = rightX;
    self->stick[1] = rightY;
    self->stick[2] = leftX;
    self->stick[3] = leftY;
    if (data[0] == 0 && self->level == 3) {
        for (i = 0; i < 12; i++) {
            self->pressureChange[i] = data[8 + i] - self->lastPressure[i];
            self->lastPressure[i] = self->pressure[i] = data[8 + i];
        }
    }
    self->modeId = data[1];
    if (ready) {
        if (self->modeId > 0 && lastModeId != 0 && self->modeId != lastModeId) {
            self->phase = 0;
            self->modeId = 0;
            self->level = 0;
        }
    }
    return self->level;
}
