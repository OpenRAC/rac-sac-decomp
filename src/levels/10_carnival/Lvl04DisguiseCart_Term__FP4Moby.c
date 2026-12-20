/* Lvl04DisguiseCart_Term__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the cart's attached moby when present, then unlinks the cart
 * record from its neighbours in the list.
 */
struct Moby;

typedef struct Node {
    struct Node *next;              /* 0x00 */
    char pad_04[0x10];
    struct Node *prev;              /* 0x14 */
    char pad_18[4];
    struct Moby *owner;             /* 0x1C */
} Node;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

void Lvl04DisguiseCart_Term__FP4Moby(struct Moby *self)
{
    Node *node = *(Node **)((char *)self + 0x58);
    Node *prev;

    if (node->owner != 0)
        MOBY_DestroyMoby__FP4MobybN21(node->owner, 1, 1, 1);
    prev = node->prev;
    if (prev != 0) {
        prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}
