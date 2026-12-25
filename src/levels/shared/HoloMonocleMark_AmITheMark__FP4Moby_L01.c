/* HoloMonocleMark_AmITheMark__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a moby is the one the live monocle mark sits on.
 */

typedef struct MarkState {
    char pad_00[0x14];
    struct Moby *target;            /* 0x14 */
} MarkState;

typedef struct Moby {
    char pad_00[0x58];
    MarkState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern Moby *D_L01_0026C178;

int HoloMonocleMark_AmITheMark__FP4Moby(Moby *moby)
{
    if ((D_L01_0026C178->flags & 1) && D_L01_0026C178->state->target == moby) {
        return 1;
    }
    return 0;
}
