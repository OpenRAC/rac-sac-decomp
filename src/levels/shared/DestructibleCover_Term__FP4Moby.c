/* DestructibleCover_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a destructible cover: removes its trigger from the trigger
 * collection when one is attached, then unlinks its list record from the
 * neighbours in the list.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_18B690.c.
 */

typedef struct Trigger Trigger;

typedef struct Node {
    struct Node *next;           /* 0x00 */
    char pad_04[0x10];
    struct Node *back;           /* 0x14 */
} Node;

typedef struct Moby Moby;

typedef struct CoverSnd {
    Moby *moby;                  /* 0x00 */
    Moby *moby4;                 /* 0x04 */
} CoverSnd;

typedef struct Cover {
    char pad_00[0x54];
    CoverSnd *snd;               /* 0x54 */
    Node *node;                  /* 0x58 */
} Cover;

extern void TriggerCollection_Remove__FP4MobyP7Trigger(Moby *moby, Trigger *trigger);

void DestructibleCover_Term__FP4Moby(Moby *self)
{
    CoverSnd *s = (CoverSnd *)((Cover *)self)->snd;
    Node *n = ((Cover *)self)->node;

    if (s->moby4 != 0) {
        if (s->moby != 0) {
            TriggerCollection_Remove__FP4MobyP7Trigger(s->moby4, (Trigger *)s->moby);
        }
    }
    if (n->back != 0) {
        n->back->next = n->next;
        if (n->next != 0) {
            n->next->back = n->back;
        }
        n->back = 0;
    }
}
