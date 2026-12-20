/* WeaponPickup_CleanupJumpBoots__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the controller context, clears a global flag and fades the level music.
 */

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void LevelMusic_Fade__FUib(unsigned int channel, int stop);
extern unsigned int D_L01_0026CB8C;

void WeaponPickup_CleanupJumpBoots__FP4Moby(void *self)
{
    CONTROLLER_SetActiveContext__FUi(2);
    D_L01_0026CB8C = 0;
    LevelMusic_Fade__FUib(0, 1);
}
