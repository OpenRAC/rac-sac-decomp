/* Adapted from the measured sibling routine FireSnake_Term__FP4Moby. */

/* PlasmaWhipWave_Term__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The line group of the moby is stopped (offset 0x10C of the object at 0x58)
 * and its sound is stopped (offset 0x2C4 of the same object).
 */

typedef struct Moby Moby;
typedef struct Line_Group Line_Group;
typedef struct MobyExtra MobyExtra;

struct MobyExtra {
    unsigned char reserved_000[4];
    Line_Group *line_group;
    unsigned char reserved_110[0x158];
    unsigned int sound_id;
};

struct Moby {
    unsigned char reserved_000[0x58];
    MobyExtra *extra;
};

extern void Line_Stop__FP10Line_Group(Line_Group *group);
extern void MOBY_StopSound__FUi(unsigned int sound);

void PlasmaWhipWave_Term__FP4Moby(Moby *moby)
{
    MobyExtra *extra = moby->extra;

    Line_Stop__FP10Line_Group((Line_Group *)((char *)extra + 4));
    MOBY_StopSound__FUi(extra->sound_id);
}
