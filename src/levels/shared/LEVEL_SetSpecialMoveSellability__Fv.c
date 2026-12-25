/* LEVEL_SetSpecialMoveSellability__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the next special move on sale once the one before it is owned; the later
 * ones wait for a certain level or for a replay of the game.
 */

extern int G_levelId;

extern int GADGET_SetSellableStatus__FUib(unsigned int gadget, int sellable);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GLOBALVARS_IsInReplayMode__Fv(void);

void LEVEL_SetSpecialMoveSellability__Fv(void)
{
    GADGET_SetSellableStatus__FUib(0x25, 1);
    if (GADGET_PlayerHasGadget__FUi(0x25)) {
        if (GLOBALVARS_IsInReplayMode__Fv() || (unsigned int)G_levelId >= 16) {
            GADGET_SetSellableStatus__FUib(0x26, 1);
        }
    }
    if (GADGET_PlayerHasGadget__FUi(0x26)) {
        if (GLOBALVARS_IsInReplayMode__Fv()) {
            GADGET_SetSellableStatus__FUib(0x27, 1);
        }
    }
}
