/* ElectricTile_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the tile's looping sound: when its sound handle is still valid,
 * stops the positional sound and decrements the shared counter.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotMissile_Term__FP4Moby.c.
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaLaserQwark_Term__FP4Moby.c.
 */
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int D_L07_0025B1B4;

struct ElectricTileState {
    unsigned char pad_00[0x38];
    unsigned int sound_handle;   /* 0x38 */
};

struct ElectricTile {
    unsigned char pad_00[0x58];
    struct ElectricTileState *state;   /* 0x58 */
};

void ElectricTile_Term__FP4Moby(struct ElectricTile *self)
{
    struct ElectricTileState *state;

    state = self->state;
    if (SOUND_IsHandleValid__FUi(state->sound_handle) != 0) {
        SOUND_StopPositionalSound__FUib(state->sound_handle, 1);
        D_L07_0025B1B4--;
    }
}
