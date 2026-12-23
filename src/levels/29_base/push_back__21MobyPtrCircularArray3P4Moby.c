/* push_back__21MobyPtrCircularArray3P4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores a moby in the slot at the tail and advances the tail, wrapping after
 * the third slot.
 */

struct Moby;

typedef struct MobyPtrCircularArray3 {
    struct Moby *slots[3];          /* 0x00 */
    unsigned int head;              /* 0x0C */
    unsigned int tail;              /* 0x10 */
} MobyPtrCircularArray3;

/* Moves an index one slot on, back to the first after the last. */
static __inline__ void Advance(unsigned int *index, unsigned int last)
{
    (*index)++;
    if (*index > last)
        *index = 0;
}

void push_back__21MobyPtrCircularArray3P4Moby(MobyPtrCircularArray3 *self, struct Moby *moby)
{
    self->slots[self->tail] = moby;
    Advance(&self->tail, 2);
}
