/* SCRNINVENTORY_Exit__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the inventory screen: stores the quick select slots, hides the two
 * widgets of the current page and releases the item models.
 */

typedef struct InventoryState {
    char pad_000[0x78];
    unsigned int *widgets;                  /* 0x078 */
    char pad_07C[0x60];
    int quickSelect[8];                     /* 0x0DC */
    char pad_0FC[0x88];
} InventoryState;

typedef struct QuickSelectData {
    int items[8];                           /* 0x00 */
} QuickSelectData;

extern QuickSelectData *GLOBALVARS_GetQuickSelectData__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void SCRNINVENTORY_ReleaseItemGeoInst__Fv(void);
extern InventoryState D_L01_003AA0B8;

void SCRNINVENTORY_Exit__Fv(void)
{
    QuickSelectData *data = GLOBALVARS_GetQuickSelectData__Fv();
    unsigned int i;

    for (i = 0; i < 8; i++) {
        data->items[i] = D_L01_003AA0B8.quickSelect[i];
    }
    HUDSOUND_Play__F9eHUDSOUND(7);
    HUD_SetWidgetVisibility__FUib(D_L01_003AA0B8.widgets[0], 0);
    HUD_SetWidgetVisibility__FUib(D_L01_003AA0B8.widgets[1], 0);
    SCRNINVENTORY_ReleaseItemGeoInst__Fv();
}
