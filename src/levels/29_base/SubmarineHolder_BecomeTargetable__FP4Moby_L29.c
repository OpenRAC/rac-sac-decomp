/* SubmarineHolder_BecomeTargetable__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the holder targetable and wakes the submarine that hangs in it.
 */

typedef struct SubmarineHolderParams {
    struct Moby *submarine;             /* 0x00 */
} SubmarineHolderParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0xE];
    SubmarineHolderParams *params;      /* 0x54 */
    char pad_58[0xC];
    int flags;                          /* 0x64 */
} Moby;

void SubmarineHolder_BecomeTargetable__FP4Moby(Moby *self)
{
    SubmarineHolderParams *params = self->params;
    Moby *submarine;

    self->flags |= 0x20;
    self->flags &= ~0x10;
    submarine = params->submarine;
    if (submarine->mode == 3) {
        submarine->mode = 0;
        submarine->flags &= ~0x20;
    }
}
