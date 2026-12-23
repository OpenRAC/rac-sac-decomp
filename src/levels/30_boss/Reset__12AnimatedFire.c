/* Reset__12AnimatedFire -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the fire: no live cards and no links between the batches.
 */
struct AnimatedFireCard {
    unsigned char reserved[0x18];
    struct AnimatedFireCard *next;
    struct AnimatedFireCard *previous;
};

struct AnimatedFire {
    unsigned char reserved[8];
    struct AnimatedFireCard batches[32];
    unsigned int field_408;
    unsigned int count;
};

void Reset__12AnimatedFire(struct AnimatedFire *animation)
{
    int i;

    animation->count = 0;
    animation->field_408 = 0;
    for (i = 0; i < 32; i++) {
        animation->batches[i].next = 0;
        animation->batches[i].previous = 0;
    }
}
