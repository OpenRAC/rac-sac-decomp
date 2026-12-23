/* SCRNQUICKSEL_UpdateUserInput__FPC14ControllerDataUi -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the selection of the quick select ring with the direction buttons or the
 * left stick and plays a sound when it lands on another usable slot.
 */

/* State of the quick select ring. */
typedef struct QuickSelectStruc {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    unsigned int previousWeapon;    /* 0x08 */
    int phase;                      /* 0x0C */
    int slot;                       /* 0x10 */
    void *layout;                   /* 0x14 */
    unsigned int *gadgets;          /* 0x18 */
    int field_1C;                   /* 0x1C */
    int lastButtons;                /* 0x20 */
    struct tHUDCYCLEFX *cycle;      /* 0x24 */
    int refresh;                    /* 0x28 */
    int mode;                       /* 0x2C */
    int timer;                      /* 0x30 */
    int lastRing;                   /* 0x34 */
} QuickSelectStruc;

extern QuickSelectStruc D_L01_003A9228;
extern float _16QuickSelectStruc$InvSlotStepRadian;

typedef struct ControllerData {
    unsigned int buttons;           /* 0x00 */
} ControllerData;

extern int CONTROLLER_GetRawLx__FPC14ControllerData(const ControllerData *pad);
extern int CONTROLLER_GetRawLy__FPC14ControllerData(const ControllerData *pad);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int abs(int value);

/* Whether the slot holds a gadget the player owns; the four-way ring has none. */
static __inline__ unsigned char IsSlotUsable(int slot)
{
    if (D_L01_003A9228.gadgets != 0 && D_L01_003A9228.mode != 4) {
        GADGET_PlayerHasGadget__FUi(D_L01_003A9228.gadgets[slot]);
        if (GADGET_PlayerHasGadget__FUi(D_L01_003A9228.gadgets[slot]))
            return 1;
    }
    return 0;
}

void SCRNQUICKSEL_UpdateUserInput__FPC14ControllerDataUi(const ControllerData *pad, unsigned int arg)
{
    int rawX = CONTROLLER_GetRawLx__FPC14ControllerData(pad);
    int rawY = CONTROLLER_GetRawLy__FPC14ControllerData(pad);
    int x = rawX - 0x80;
    int y = 0x80 - rawY;
    int before = D_L01_003A9228.slot;
    int buttons = pad != 0 ? pad->buttons & 0xF : 0;

    if (buttons != 0) {
        if (buttons != D_L01_003A9228.lastButtons) {
            int slot = D_L01_003A9228.slot;

            if (buttons & 1) {
                slot = 6;
                if (buttons & 4)
                    slot = 7;
                else if (buttons & 8)
                    slot = 5;
            } else if (buttons & 2) {
                slot = 2;
                if (buttons & 4)
                    slot = 1;
                else if (buttons & 8)
                    slot = 3;
            } else if (buttons & 4) {
                slot = 0;
            } else if (buttons & 8) {
                slot = 4;
            }
            D_L01_003A9228.lastButtons = buttons;
            if (D_L01_003A9228.mode == 4) {
                D_L01_003A9228.slot = slot - (slot & 1);
                if (before != D_L01_003A9228.slot)
                    HUDSOUND_Play__F9eHUDSOUND(8);
                return;
            }
            if (D_L01_003A9228.slot < 0) {
                D_L01_003A9228.slot = slot;
            } else if (slot != D_L01_003A9228.slot) {
                int step = slot - D_L01_003A9228.slot;

                if (abs(step) < 3)
                    D_L01_003A9228.slot = step > 0 ? D_L01_003A9228.slot + 1
                                                   : D_L01_003A9228.slot - 1;
                else if ((D_L01_003A9228.slot == 0 && slot - 8 >= -2)
                         || (D_L01_003A9228.slot == 6 && slot == 0))
                    D_L01_003A9228.slot = 7;
                else
                    D_L01_003A9228.slot = slot;
            }
        }
    } else {
        D_L01_003A9228.lastButtons = 0;
        if ((float)(x * x) + (float)(y * y) > 12100.0f)
            D_L01_003A9228.slot =
                (unsigned int)(_16QuickSelectStruc$InvSlotStepRadian * 0.392699093f);
    }
    D_L01_003A9228.slot %= 8;
    if (D_L01_003A9228.mode == 4) {
        D_L01_003A9228.slot -= D_L01_003A9228.slot & 1;
        if (before != D_L01_003A9228.slot)
            HUDSOUND_Play__F9eHUDSOUND(8);
    }
    if (IsSlotUsable(D_L01_003A9228.slot) && before != D_L01_003A9228.slot)
        HUDSOUND_Play__F9eHUDSOUND(8);
}
