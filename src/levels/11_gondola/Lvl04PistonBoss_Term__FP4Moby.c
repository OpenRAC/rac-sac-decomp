/* Lvl04PistonBoss_Term__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the piston boss: unlinks the record's embedded node (moving its
 * link word into the stored neighbour), then destroys the owner's attached moby.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_190CD0.c.
 */

struct Node {
    int w00;
    char pad04[0x10];
    struct Node *p14;
};

struct Rec {
    unsigned int w00;
    char pad04[0x10];
    struct Node *p14;
};

struct Owner {
    char pad00[0x20];
    char *item;             /* 0x20 */
};

struct Moby {
    char pad00[0x54];
    struct Owner *owner;    /* 0x54 */
    struct Rec *rec;        /* 0x58 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(void *moby, int a, int b, int c);

void Lvl04PistonBoss_Term__FP4Moby(struct Moby *self)
{
    struct Rec *rec;
    struct Owner *owner;
    struct Node *p;
    struct Node *q;

    rec = self->rec;
    owner = self->owner;
    p = rec->p14;
    if (p != 0) {
        p->w00 = rec->w00;
        q = (struct Node *)rec->w00;
        if (q == 0) {
            rec->p14 = 0;
        } else {
            q->p14 = rec->p14;
            rec->p14 = 0;
        }
    }
    if (owner->item != 0) {
        MOBY_DestroyMoby__FP4MobybN21(owner->item, 1, 1, 1);
        owner->item = 0;
    }
}
