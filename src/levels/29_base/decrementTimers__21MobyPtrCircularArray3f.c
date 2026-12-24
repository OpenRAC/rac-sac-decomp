/* decrementTimers__21MobyPtrCircularArray3f -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the given time off the timer of every moby in the ring.
 */

typedef struct Moby {
    char pad_00[0x70];
    float timer;                    /* 0x70 */
} Moby;

typedef struct MobyPtrCircularArray3 {
    Moby *slots[3];                 /* 0x00 */
    unsigned int head;              /* 0x0C */
    unsigned int tail;              /* 0x10 */
} MobyPtrCircularArray3;

void decrementTimers__21MobyPtrCircularArray3f(MobyPtrCircularArray3 *self, float time)
{
    unsigned int i = self->head;

    if (self->slots[i] == 0)
        return;
    while (i != self->tail) {
        self->slots[i]->timer -= time;
        i++;
        i %= 3;
    }
}
