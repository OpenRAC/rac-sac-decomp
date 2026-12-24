/* HUD_DebugScreensMode_Init__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the debug screens mode: selects its controller context, sets the
 * colour of the mode and raises its flag.
 */

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern unsigned int D_FE_000FB648;
extern unsigned char D_FE_000FB640;

int HUD_DebugScreensMode_Init__Fv(void)
{
    CONTROLLER_SetActiveContext__FUi(0x8000);
    D_FE_000FB640 = 1;
    D_FE_000FB648 = 0xE0FFFFFF;
    return 1;
}
