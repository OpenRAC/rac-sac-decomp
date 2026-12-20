/* GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FD520.c (commit 3470a58cb).
 */

typedef struct {
    char pad00[0x20];
    unsigned char has_range;
    char pad21[3];
    float range_start;
    float range_end;
} Preset;

typedef struct {
    Preset *preset;
    char state[0x20];
    float limit;
} Entry;

extern void MU_OscillatorResetRandom__FP13MU_OscillatorPC18MU_OscillatorRangei(char *state, char *preset, int mode);
extern void GCSENEMY_WiggleMotorBeginSpin__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfigff(Entry *entry, Preset *preset, float start, float end);

void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(Entry *entry, Preset *preset)
{
    entry->preset = preset;
    MU_OscillatorResetRandom__FP13MU_OscillatorPC18MU_OscillatorRangei(entry->state, (char *)preset, 2);
    if (preset->has_range != 0)
        GCSENEMY_WiggleMotorBeginSpin__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfigff(entry, preset, preset->range_start, preset->range_end);
    else
        entry->limit = 1.0e30f;
}
