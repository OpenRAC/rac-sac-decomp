/* PAUSEMODE_ChangeControlContextHackery__FUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the active controller context in a pause-mode global and switches
 * the controller to context 0x200 unless the requested mode is 1.
 */

extern int D_FE_001448FC;
extern int CONTROLLER_GetActiveContext__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void PAUSEMODE_ChangeControlContextHackery__FUi(unsigned int mode)
{
    D_FE_001448FC = CONTROLLER_GetActiveContext__Fv();
    if (mode != 1) {
        CONTROLLER_SetActiveContext__FUi(0x200);
    }
}
