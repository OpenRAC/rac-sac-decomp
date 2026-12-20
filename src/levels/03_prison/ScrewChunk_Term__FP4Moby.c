/* ScrewChunk_Term__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notifies the screwlevator that this chunk is destroyed, then unlinks the
 * chunk record from its neighbours in the list.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_18A280.c.
 */
struct Moby;

typedef struct Node {
    struct Node *next;
    char pad_04[0x10];
    struct Node *prev;
    unsigned int index;
    struct Moby *owner;
} Node;

extern void Arena1Screwlevator_ChunkDestroyed__FP4MobyUi(struct Moby *moby, unsigned int index);

void ScrewChunk_Term__FP4Moby(struct Moby *self)
{
    Node *node = *(Node **)((char *)self + 0x58);
    Node *prev;

    Arena1Screwlevator_ChunkDestroyed__FP4MobyUi(node->owner, node->index);
    prev = node->prev;
    if (prev != 0) {
        prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}
