/* LEDGEGRAB_UpdateControlsNormal_Analog__FP7RATCHET -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a fixed damping value on the ratchet, copies a stored control
 * value into a second field, then runs the player's damp-control step.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_050078.c.
 */

typedef struct RATCHET {
    char pad_00[0x90];
    float f_90;               /* 0x90 */
    char pad_94[0x138 - 0x94];
    float f_138;              /* 0x138 */
    char pad_13C[0x164 - 0x13C];
    float f_164;              /* 0x164 */
} RATCHET;

extern void PLAYER_GainDampControlDirStr__FP6PLAYER(void *player);

void LEDGEGRAB_UpdateControlsNormal_Analog__FP7RATCHET(RATCHET *self)
{
    self->f_138 = 0.05f;
    self->f_164 = self->f_90;
    PLAYER_GainDampControlDirStr__FP6PLAYER(self);
}
