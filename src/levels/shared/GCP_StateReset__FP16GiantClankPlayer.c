/* GCP_StateReset__FP16GiantClankPlayer -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the player's state word, makes the current sub-item the active one,
 * and calls its virtual handler through the item's method table.
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_174150.c.
 */

typedef struct VT {
    char pad_00[0x18];
    short off_18;            /* 0x18: offset applied to the item pointer */
    short pad_1A;
    void (*fn_1C)(char *item, char *player);   /* 0x1C */
} VT;

typedef struct Item {
    VT *vt;                  /* 0x00 */
} Item;

typedef struct GiantClankPlayer {
    char pad_00[0xAF0];
    int state_AF0;           /* 0xAF0 */
    Item *active_AF4;        /* 0xAF4 */
    Item *cur_AF8;           /* 0xAF8 */
} GiantClankPlayer;

void GCP_StateReset__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    Item *item;

    self->state_AF0 = 0;
    item = self->cur_AF8;
    self->active_AF4 = item;
    item->vt->fn_1C((char *)item + item->vt->off_18, (char *)self);
}
