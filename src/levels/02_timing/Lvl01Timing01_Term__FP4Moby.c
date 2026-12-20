/* Lvl01Timing01_Term__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops each laser beam record in the moby's private table.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_013368.c.
 */

typedef struct {
    char pad00[0x58];
    char *table;               /* 0x58 */
} Lvl01TimingMoby;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);

void Lvl01Timing01_Term__FP4Moby(Lvl01TimingMoby *moby) {
    char *record;
    char *end;

    record = moby->table;
    end = record + 0x450;
    do {
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(record);
        record += 0x114;
    } while (record < end);
}
