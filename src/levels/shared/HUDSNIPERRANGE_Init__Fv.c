/* HUDSNIPERRANGE_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the sniper range HUD, loads its texture asset and stores the
 * returned handle in a module global.
 */

extern void HUDSNIPERRANGE_Terminate__Fv(void);
extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern int D_L01_0025CC48;

void HUDSNIPERRANGE_Init__Fv(void)
{
    HUDSNIPERRANGE_Terminate__Fv();
    D_L01_0025CC48 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0xAD91881D, 9);
}
