/* BeeMine_Term__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the buzz sound, then unlinks the record's embedded node from its list.
 * Adapted from rac5-sm-decomp src/levels/19_multiplayer_04/LEVEL_19_159A68.c.
 */

struct Moby;

struct BeeMineNode {
    struct BeeMineNode *next;
    char pad04[0x10];
    struct BeeMineNode *prev;
};

struct BeeMineRec {
    char pad00[4];
    struct BeeMineNode node;
};

struct BeeMineObj {
    char pad00[0x58];
    struct BeeMineRec *rec;
};

extern void BeeMine_StopBuzzSound__FP4Moby(struct Moby *self);

void BeeMine_Term__FP4Moby(struct Moby *self)
{
    struct BeeMineRec *rec;
    struct BeeMineNode *node;

    rec = ((struct BeeMineObj *)self)->rec;
    BeeMine_StopBuzzSound__FP4Moby(self);
    node = &rec->node;
    if (node->prev) {
        node->prev->next = node->next;
        if (node->next)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}
