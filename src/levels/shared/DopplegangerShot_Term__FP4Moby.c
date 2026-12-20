/* DopplegangerShot_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the two line groups held in the shot's sub-record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16BBF8.c (loop shape).
 */

typedef struct {
    char data[0x60];
} LineGroup;

extern void Line_Stop__FP10Line_Group(LineGroup *group);

void DopplegangerShot_Term__FP4Moby(char *moby)
{
    LineGroup *grp;
    unsigned int i;

    grp = (LineGroup *)(*(char **)(moby + 0x58) + 8);
    for (i = 0; i < 2; i++) {
        Line_Stop__FP10Line_Group(grp);
        grp++;
    }
}
