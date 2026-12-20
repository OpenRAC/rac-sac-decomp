/* GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FD100.c (commit 3470a58cb).
 */

typedef struct {
    char *preset;
    char state[0x40];
    int word44;
    int word48;
} Entry;

extern void MU_OscillatorResetRandom__FP13MU_OscillatorPC18MU_OscillatorRangei(char *state, char *preset, int mode);

void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *handle, char *preset)
{
    Entry *entry = (Entry *)handle;

    entry->preset = preset;
    MU_OscillatorResetRandom__FP13MU_OscillatorPC18MU_OscillatorRangei(entry->state, preset, 4);
    entry->word44 = 0;
    entry->word48 = 0;
}
