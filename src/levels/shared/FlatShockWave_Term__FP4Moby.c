/* FlatShockWave_Term__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys each particle group in the moby's private table.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_013368.c.
 */

typedef struct {
    char pad00[0x58];
    char *table;               /* 0x58 */
} FlatShockWaveMoby;

extern void PAR_DestroyGroup__FP9PAR_Group(void *group);

void FlatShockWave_Term__FP4Moby(FlatShockWaveMoby *moby) {
    char *record;
    char *end;

    record = moby->table;
    end = record + 0x230;
    do {
        PAR_DestroyGroup__FP9PAR_Group(record);
        record += 0x1C;
    } while (record < end);
}
