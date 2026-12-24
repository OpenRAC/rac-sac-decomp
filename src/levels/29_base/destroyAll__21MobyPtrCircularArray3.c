/* destroyAll__21MobyPtrCircularArray3 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every moby in the ring and clears its slot.
 */

struct Moby;

typedef struct MobyPtrCircularArray3 {
    struct Moby *slots[3];          /* 0x00 */
    unsigned int head;              /* 0x0C */
    unsigned int tail;              /* 0x10 */
} MobyPtrCircularArray3;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void destroyAll__21MobyPtrCircularArray3(MobyPtrCircularArray3 *self)
{
    unsigned int i;

    if (self->slots[self->head] == 0)
        return;
    i = self->head;
    while (i != self->tail) {
        MOBY_DestroyMoby__FP4MobybN21(self->slots[i], 1, 1, 1);
        self->slots[i] = 0;
        i++;
        i %= 3;
    }
}
