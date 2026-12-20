/* TangleVineBlossom_Term__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the blossom record from its list neighbours, then deletes its
 * attached audio event when one is set.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1AC770.c.
 */

typedef struct TangleNode TangleNode;

struct TangleNode {
    TangleNode *prev;               /* 0x00 */
    char pad04[0x10];
    TangleNode *next;               /* 0x14 */
    char pad18[0x28];
    void *audio;                    /* 0x40 */
};

struct Moby {
    char pad00[0x58];
    TangleNode *node;               /* 0x58 */
};

extern void AudioEvent_Delete__FP10AudioEvent(void *event);

void TangleVineBlossom_Term__FP4Moby(struct Moby *self)
{
    TangleNode *r = self->node;
    TangleNode *n = r->next;
    TangleNode *p;

    if (n != 0) {
        n->prev = r->prev;
        p = r->prev;
        if (p != 0) p->next = r->next;
        r->next = 0;
    }
    if (r->audio != 0) AudioEvent_Delete__FP10AudioEvent(r->audio);
}
