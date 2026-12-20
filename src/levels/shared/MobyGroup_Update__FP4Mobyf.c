/* MobyGroup_Update__FP4Mobyf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts each group member whose state is not 1 and that has not been marked
 * yet, then destroys the group object once every member is marked.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_191BE8.c.
 */

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Entry;

typedef struct {
    Entry *ents[8];
    char pad20[0xC];
    unsigned char mask;    /* 0x2C */
    unsigned char count;   /* 0x2D */
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char hits;    /* 0x45 */
    char pad46[0xE];
    Rec *rec;              /* 0x54 */
} Obj;

extern void MOBY_DestroyMoby__FP4MobybN21(Obj *o, int a, int b, int c);

void MobyGroup_Update__FP4Mobyf(Obj *o, float dt)
{
    Rec *rec = o->rec;
    unsigned char i;
    int bit;

    for (i = 0; i < rec->count; i++) {
        if ((rec->ents[i]->flags & 7) != 1) {
            bit = 1 << i;
            if ((rec->mask & bit) == 0) {
                o->hits = o->hits + 1;
                rec->mask = rec->mask | bit;
            }
        }
    }
    if (rec->mask == (unsigned char)((1 << rec->count) - 1)) {
        MOBY_DestroyMoby__FP4MobybN21(o, 1, 1, 1);
    }
}
