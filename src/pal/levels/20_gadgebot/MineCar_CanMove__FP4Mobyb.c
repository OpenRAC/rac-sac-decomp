/* MineCar_CanMove__FP4Mobyb -- 144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether the mine car can still move forward or backward on its track.
 */

typedef struct Track {
    char pad_00[0x14];
    unsigned short numPoints;       /* 0x14 */
} Track;

typedef struct MineCarParams {
    char pad_00[0xC];
    Track *track;                   /* 0x0C */
} MineCarParams;

typedef struct MineCarState {
    char pad_00[0x18];
    int segment;                    /* 0x18 */
    float fraction;                 /* 0x1C */
    char pad_20[0x8];
    unsigned int blocked;           /* 0x28: bit 0 forward, bit 1 backward */
} MineCarState;

typedef struct Moby {
    char pad_00[0x54];
    MineCarParams *params;          /* 0x54 */
    MineCarState *state;            /* 0x58 */
} Moby;

int MineCar_CanMove__FP4Mobyb(Moby *moby, int forward)
{
    MineCarState *state = moby->state;
    Track *track = moby->params->track;

    if (forward) {
        if (state->blocked & 1)
            return 0;
        if (state->segment >= track->numPoints - 1)
            return 0;
    } else {
        if (state->blocked & 2)
            return 0;
        if (state->segment == 0 && state->fraction - 7.5f * (1.0f / 25.0f) <= 0.0f)
            return 0;
    }
    return 1;
}
