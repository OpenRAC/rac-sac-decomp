/* HUD_RenderHealth__Fv -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the health display while its element is visible, in the form that fits
 * the current character. The value 0 has a test of its own but is
 * drawn like the default.
 */

typedef struct HUD_MainHudElementData {
    unsigned int state;          /* 0x00 */
    char pad_04[8];
    unsigned int nextState;      /* 0x0C */
    char pad_10[0x1C];
    float field_2C;             /* 0x2C */
} HUD_MainHudElementData;

extern HUD_MainHudElementData HUD_HealthData;
extern int D_L01_0025CD18;

extern void HUD_RenderHealthFlyingGiantClank__FP22HUD_MainHudElementData(HUD_MainHudElementData *data);
extern void HUD_RenderHealthGiantClank__FP22HUD_MainHudElementData(HUD_MainHudElementData *data);
extern void HUD_RenderHealthNormal__FP22HUD_MainHudElementData(HUD_MainHudElementData *data);

void HUD_RenderHealth__Fv(void)
{
    HUD_MainHudElementData *data = &HUD_HealthData;

    switch (data->state) {
    case 2:
    case 3:
    case 5:
    case 8:
        switch (D_L01_0025CD18) {
        case 1:
            HUD_RenderHealthFlyingGiantClank__FP22HUD_MainHudElementData(data);
            break;
        case 2:
            HUD_RenderHealthGiantClank__FP22HUD_MainHudElementData(data);
            break;
        case 0:
        default:
            HUD_RenderHealthNormal__FP22HUD_MainHudElementData(data);
            break;
        }
        break;
    }
}
