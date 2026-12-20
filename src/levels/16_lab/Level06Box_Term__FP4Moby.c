/* Level06Box_Term__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the box node from its list neighbours, then destroys the moby
 * linked from the object's link record when one is present.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1AC770.c (list unlink shape).
 */

struct Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

struct BoxNode {
    struct BoxNode *prev;           /* 0x00 */
    unsigned char pad04[0x10];
    struct BoxNode *next;           /* 0x14 */
};

struct Link54 {
    unsigned char pad00[0xC];
    struct Moby *child;             /* 0x0C */
};

struct Moby {
    unsigned char pad00[0x54];
    struct Link54 *link;            /* 0x54 */
    struct BoxNode *box;            /* 0x58 */
};

void Level06Box_Term__FP4Moby(struct Moby *self)
{
    struct Link54 *link = self->link;
    struct BoxNode *box = self->box;
    struct BoxNode *next = box->next;

    if (next != 0) {
        struct BoxNode *prev;

        next->prev = box->prev;
        prev = box->prev;
        if (prev != 0) {
            prev->next = box->next;
        }
        box->next = 0;
    }
    if (link->child != 0) {
        MOBY_DestroyMoby__FP4MobybN21(link->child, 1, 1, 1);
    }
}
