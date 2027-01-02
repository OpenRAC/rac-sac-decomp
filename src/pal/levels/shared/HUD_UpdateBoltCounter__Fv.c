/* HUD_UpdateBoltCounter__Fv -- 188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the bolt counter element, fades its highlight out, and keeps the
 * counter on screen while a bolt multiplier is active, except in four levels.
 */

typedef struct HUD_MainHudElementData {
    unsigned int state;         /* 0x00 */
    char pad_04[8];
    unsigned int nextState;     /* 0x0C */
    char pad_10[0x1C];
    float field_2C;             /* 0x2C */
} HUD_MainHudElementData;

typedef struct GlobalVars {
    char pad_000[0xECC];
    int level;                  /* 0xECC */
} GlobalVars;

extern HUD_MainHudElementData HUD_BoltCounterData;
extern float D_L01_0025CE58;
extern GlobalVars *pGV;

extern void HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(HUD_MainHudElementData *data);
extern unsigned int GLOBALVARS_GetBoltMultiplier__Fv(void);
extern void HUD_ShowBoltCounter__Fi(int time);

void HUD_UpdateBoltCounter__Fv(void)
{
    HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(&HUD_BoltCounterData);
    HUD_BoltCounterData.state = HUD_BoltCounterData.nextState;
    D_L01_0025CE58 -= 0.2f;
    if (D_L01_0025CE58 < 0.0f) {
        D_L01_0025CE58 = 0.0f;
    }
    if (GLOBALVARS_GetBoltMultiplier__Fv() > 1) {
        switch (pGV->level) {
        case 8:
        case 17:
        case 24:
        case 26:
            break;
        default:
            HUD_ShowBoltCounter__Fi(75);
            break;
        }
    }
}
