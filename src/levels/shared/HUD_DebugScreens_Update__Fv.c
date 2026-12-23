/* HUD_DebugScreens_Update__Fv -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the buttons of the debug screen viewer: steps through the screens,
 * switches the colour, asks for a screenshot and keeps the index in range.
 */

extern int HUD_GetNumberOfScreens__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int D_FE_000FB644;
extern unsigned int D_FE_000FB648;
extern unsigned char D_FE_000FB64C;
extern unsigned char G_bSaveScreenShot;

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ void ClampIndex(int *index, int low, int high)
{
    *index = *Clamp(index, &low, &high);
}

void HUD_DebugScreens_Update__Fv(void)
{
    int count = HUD_GetNumberOfScreens__Fv();
    unsigned int buttons = CONTROLLER_GetButtonsPressed__FUi(0x8000);

    if (buttons & 0x100) {
        D_FE_000FB644--;
    } else if (buttons & 0x200) {
        D_FE_000FB644++;
    }
    if (buttons & 0x20) {
        D_FE_000FB648 = D_FE_000FB648 == 0xE0FFFFFF ? 0 : 0xE0FFFFFF;
    } else if (buttons & 0x40) {
        D_FE_000FB64C = 1;
    } else if (buttons & 0x800) {
        G_bSaveScreenShot = 1;
    }
    if (count > 0) {
        ClampIndex(&D_FE_000FB644, 0, count - 1);
    }
}
