/* Dirty__6ApeObj -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the object as dirty unless it is already.
 */

#define APEOBJ_DIRTY (1LL << 36)

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long flags;       /* 0xA0 */
} ApeObj;

void Dirty__6ApeObj(ApeObj *self)
{
    if (!(self->flags & APEOBJ_DIRTY)) {
        self->flags |= APEOBJ_DIRTY;
    }
}
