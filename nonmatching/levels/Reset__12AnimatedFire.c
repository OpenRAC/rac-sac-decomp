/* LEVEL30.REL 0x112A28, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x112A34 (48 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct FireCard {
    unsigned char reserved[0x18];
    struct FireCard *next;
    struct FireCard *previous;
};

struct AnimatedFire {
    unsigned char reserved[8];
    struct FireCard batches[32];
    unsigned int field_408;
    unsigned int count;
};

void Reset__12AnimatedFire(struct AnimatedFire *animation)
{
    int remaining;
    struct FireCard *batch;

    animation->count = 0;
    remaining = 31;
    animation->field_408 = 0;
    batch = animation->batches;
    do {
        batch->next = 0;
        --remaining;
        batch->previous = 0;
        ++batch;
    } while (remaining >= 0);
}
