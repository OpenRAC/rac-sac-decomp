/* HUD_ShowAmmoCounter_R__Fi -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Requests that the second ammo counter be shown for the given number of frames,
 * unless the element is locked.
 */

typedef struct HUD_MainHudElementData {
    unsigned int state;         /* 0x00 */
    char pad_04[4];
    int request;                /* 0x08 */
    char pad_0C[4];
    int locked;                 /* 0x10 */
    char pad_14[0xC];
    unsigned int showTime;      /* 0x20 */
} HUD_MainHudElementData;

extern HUD_MainHudElementData HUD_AmmoCounterData_R;

void HUD_ShowAmmoCounter_R__Fi(int frames)
{
    HUD_MainHudElementData *data = &HUD_AmmoCounterData_R;

    if (data->locked == 0) {
        data->request = 2;
        data->showTime = (unsigned int)(frames * 0.016667f * 25.0f);
    }
}
