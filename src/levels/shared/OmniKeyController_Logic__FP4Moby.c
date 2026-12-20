/* OmniKeyController_Logic__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame logic of the omni key controller: unless the game is over, updates
 * the game speed, the tiles, the prongs and the chambers in turn.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUD_ForceHideAllMainGameHuds__FUi.c.
 */
struct Moby;

extern int OmniKeyController_IsGameOver__FP4Moby(struct Moby *moby);
extern void OmniKeyController_UpdateGameSpeed__FP4Moby(struct Moby *moby);
extern void OmniKeyController_DeployTiles__FP4Moby(struct Moby *moby);
extern void OmniKeyController_UpdateProngs__FP4Moby(struct Moby *moby);
extern void OmniKeyController_UpdateChambers__FP4Moby(struct Moby *moby);

void OmniKeyController_Logic__FP4Moby(struct Moby *moby)
{
    if (!OmniKeyController_IsGameOver__FP4Moby(moby)) {
        OmniKeyController_UpdateGameSpeed__FP4Moby(moby);
        OmniKeyController_DeployTiles__FP4Moby(moby);
        OmniKeyController_UpdateProngs__FP4Moby(moby);
        OmniKeyController_UpdateChambers__FP4Moby(moby);
    }
}
