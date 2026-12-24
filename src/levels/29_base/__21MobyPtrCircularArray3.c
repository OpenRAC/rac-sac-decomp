/* __21MobyPtrCircularArray3 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an empty ring of three moby pointers.
 */

struct Moby;

typedef struct MobyPtrCircularArray3 {
    struct Moby *slots[3];          /* 0x00 */
    unsigned int head;              /* 0x0C */
    unsigned int tail;              /* 0x10 */
} MobyPtrCircularArray3;

MobyPtrCircularArray3 *__21MobyPtrCircularArray3(MobyPtrCircularArray3 *self)
{
    unsigned int i;

    self->tail = 0;
    self->head = 0;
    for (i = 0; i < 3; i++)
        self->slots[i] = 0;
    return self;
}
