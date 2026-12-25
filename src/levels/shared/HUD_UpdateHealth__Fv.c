/* HUD_UpdateHealth__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the health element and moves it to its next state. In states 3
 * and 5 the value at 0x2C is limited to 1 in a local that is never read:
 * the retail code makes the comparison without using its outcome, and the
 * assignment behind it is inferred.
 */

typedef struct HUD_MainHudElementData {
    unsigned int state;         /* 0x00 */
    char pad_04[8];
    unsigned int nextState;     /* 0x0C */
    char pad_10[0x1C];
    float field_2C;             /* 0x2C */
} HUD_MainHudElementData;

extern HUD_MainHudElementData HUD_HealthData;

extern void HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(HUD_MainHudElementData *data);

void HUD_UpdateHealth__Fv(void)
{
    HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(&HUD_HealthData);
    if (HUD_HealthData.state == 3 || HUD_HealthData.state == 5) {
        float amount = HUD_HealthData.field_2C;

        if (amount > 1.0f) {
            amount = 1.0f;
        }
    }
    HUD_HealthData.state = HUD_HealthData.nextState;
}
