/* __10MemoryCard -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the memory card object: sets the first word to 4, clears the
 * next two words, and clears the low ten flag bits of the flags word at 0x0C.
 */

struct MemoryCard {
    int field_00;             /* 0x00 */
    int field_04;             /* 0x04 */
    int field_08;             /* 0x08 */
    unsigned int flags_0C;    /* 0x0C */
};

struct MemoryCard *__10MemoryCard(struct MemoryCard *self)
{
    int flags;

    flags = self->flags_0C;
    flags &= ~0x1;
    flags &= ~0x2;
    flags &= ~0x4;
    flags &= ~0x8;
    flags &= ~0x10;
    flags &= ~0x20;
    flags &= ~0x40;
    flags &= ~0x80;
    flags &= ~0x100;
    flags &= ~0x200;
    self->field_00 = 4;
    self->field_04 = 0;
    self->field_08 = 0;
    self->flags_0C = flags;
    return self;
}
