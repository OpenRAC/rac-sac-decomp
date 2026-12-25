/* MineBouncer_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a freshly spawned bouncer mine: sets two of its moby attributes
 * and clears a field of its state.
 */

typedef struct BouncerState {
    char pad_00[0x48];
    int unk_48;                     /* 0x48 */
} BouncerState;

typedef struct Moby {
    char pad_00[0x58];
    BouncerState *state;            /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x10];
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

int MineBouncer_Init__FP4Moby(Moby *moby)
{
    BouncerState *state = moby->state;

    moby->unk_78_16 = 2;
    moby->flags |= 0x1000;
    state->unk_48 = 0;
    return 1;
}
