/* SubmarineHolder_Init__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Accepts the holder only when a submarine is linked to it.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                    /* 0x30 */
} MobyType;

typedef struct SubmarineHolderParams {
    struct Moby *submarine;             /* 0x00 */
} SubmarineHolderParams;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x10];
    SubmarineHolderParams *params;      /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;                 /* 0x64 */
} Moby;

int SubmarineHolder_Init__FP4Moby(Moby *self)
{
    Moby *submarine = self->params->submarine;

    if (submarine == 0 || submarine->type->id != 0xFC740AA3) {
        return 0;
    }
    self->flags |= 0x10;
    return 1;
}
