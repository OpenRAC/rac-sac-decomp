/* EnemyWave_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records in the linked block whether the record's third word is empty, then
 * reports 1 unless it is empty, the first two words are zero and the object
 * is not in state 4.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_16F440.c.
 */

typedef struct Rec {
    int w0;
    int w4;
    int w8;
} Rec;

typedef struct Link {
    char pad_00[0x6A];
    unsigned char empty;    /* 0x6A */
} Link;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;    /* 0x45 */
    char pad_46[0xE];
    Rec *rec;               /* 0x54 */
    Link *link;             /* 0x58 */
} Obj;

int EnemyWave_Init__FP4Moby(Obj *self)
{
    Rec *rec = self->rec;
    Link *link = self->link;
    int empty;

    empty = rec->w8 == 0;
    link->empty = empty;
    if (empty && rec->w0 == 0 && rec->w4 == 0 && self->state != 4)
        return 0;
    return 1;
}
