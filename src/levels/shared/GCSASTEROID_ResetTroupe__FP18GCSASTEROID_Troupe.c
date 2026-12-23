/* GCSASTEROID_ResetTroupe__FP18GCSASTEROID_Troupe -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the fragment troupes of an asteroid troupe, drops the model objects
 * of its asteroid groups and clears the actor list. As shipped, the object
 * pointer is cleared before it is used and the inner loop never advances to
 * the next asteroid.
 */

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void (*func)(void *);       /* 0x4 */
};

struct ApeObj {
    char pad_00[0x0C];
    struct VtblEntry *vtbl;     /* 0x0C */
};

struct FragTroupe {
    char pad_00[0x68];
};

struct Asteroid {
    char pad_00[0x54];
    struct ApeObj *object;      /* 0x54 */
};

struct AsteroidGroup {
    struct AsteroidGroup *next; /* 0x00 */
    char pad_04[8];
    struct Asteroid *items;     /* 0x0C */
    int count;                  /* 0x10 */
};

struct AsteroidTroupe {
    char pad_00[8];
    struct AsteroidGroup *groups;   /* 0x08 */
    char pad_0C[0x34];
    struct FragTroupe *frags;       /* 0x40 */
    int frag_count;                 /* 0x44 */
};

extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(struct FragTroupe *troupe);
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);
extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(struct AsteroidTroupe *troupe);

void GCSASTEROID_ResetTroupe__FP18GCSASTEROID_Troupe(struct AsteroidTroupe *troupe)
{
    struct FragTroupe *frag;
    struct FragTroupe *frag_end;
    struct AsteroidGroup *group;
    struct Asteroid *item;
    struct Asteroid *end;

    frag = troupe->frags;
    frag_end = frag + troupe->frag_count;
    for (; frag != frag_end; frag++) {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(frag);
    }

    for (group = troupe->groups; group != 0; group = group->next) {
        item = group->items;
        end = item + group->count;
        do {
            if (item->object != 0) {
                item->object = 0;
                SetVisible__6ApeObjbT1(item->object, 0, 0);
                item->object->vtbl[2].func((char *)item->object + item->object->vtbl[2].delta);
            }
        } while (item != end);
    }
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(troupe);
}
