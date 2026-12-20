/* Lvl10Elevator_Term__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the record from its list neighbours, then stops its sound when the
 * stored handle is not the invalid handle.
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/Kingpin_Term__FP4Moby.c.
 */

extern void MOBY_StopSound__FUi(unsigned int handle);
extern int G_invalidSoundHandle;

struct Node {
    struct Node *prev;          /* 0x00 */
    unsigned char pad04[0x10];
    struct Node *next;          /* 0x14 */
};

struct Rec {
    unsigned char pad00[4];
    struct Node link;           /* 0x04 */
    unsigned char pad1C[0x10];
    unsigned int handle;        /* 0x2C */
};

struct Object {
    unsigned char pad00[0x58];
    struct Rec *field_58;
};

void Lvl10Elevator_Term__FP4Moby(struct Object *object)
{
    struct Rec *r = object->field_58;
    struct Node *l = &r->link;
    struct Node *n = l->next;
    struct Node *p;

    if (n != 0) {
        n->prev = l->prev;
        p = l->prev;
        if (p != 0) {
            p->next = l->next;
        }
        l->next = 0;
    }
    if (r->handle != (unsigned int)G_invalidSoundHandle) {
        MOBY_StopSound__FUi(r->handle);
    }
}
