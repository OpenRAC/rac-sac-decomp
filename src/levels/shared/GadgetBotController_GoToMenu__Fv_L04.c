/* GadgetBotController_GoToMenu__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects segment 0, the challenge menu, and resets the controller.
 */

extern int D_L04_00289C9C;

extern void GadgetBotController_Reset__FbT0(int a, int b);

void GadgetBotController_GoToMenu__Fv(void)
{
    D_L04_00289C9C = 0;
    GadgetBotController_Reset__FbT0(1, 0);
}
