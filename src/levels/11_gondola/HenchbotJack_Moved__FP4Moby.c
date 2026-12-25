/* HenchbotJack_Moved__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the henchbot's world grid entry for renewal after a move, unless flag
 * bit 3 of the moby is set, as its death does.
 */

typedef struct JackData {
    char pad_00[0x8C];
    unsigned char moved;            /* 0x8C */
} JackData;

typedef struct Moby {
    char pad_00[0x58];
    JackData *data;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

void HenchbotJack_Moved__FP4Moby(Moby *self)
{
    JackData *data = self->data;

    if (!(self->flags & 8))
        data->moved = 1;
}
