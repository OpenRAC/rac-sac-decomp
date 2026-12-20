/* GCSBOMBER_DestroyActor__FP15GCSBOMBER_Actor -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the destroy callback of the actor's table entry, then calls the
 * destroy callback of every entry in the table.
 */

typedef struct Rec {
    char pad0[4];                   /* 0x00 */
    void (*f4)(char *o);            /* 0x04 */
    char pad8[4];                   /* 0x08 */
    void (*fC)(char *o);            /* 0x0C */
    char pad10[0xC];                /* 0x10 */
} Rec;                              /* size 0x1C */

typedef struct Mgr {
    Rec *items;                     /* 0x00 */
    int count;                      /* 0x04 */
} Mgr;

extern Mgr D_L24_0025AF28;

void GCSBOMBER_DestroyActor__FP15GCSBOMBER_Actor(char *self)
{
    Rec *e;
    Rec *r;
    Rec *end;
    void (*cb)(char *o);
    int idx;

    idx = *(int *)(self + 4);
    e = D_L24_0025AF28.items + idx;
    cb = e->fC;
    if (cb != 0) {
        cb(self);
    }
    r = D_L24_0025AF28.items;
    end = r + D_L24_0025AF28.count;
    if (r != end) {
        do {
            if (r->f4 != 0) {
                r->f4(self);
            }
            r++;
        } while (r != end);
    }
}
