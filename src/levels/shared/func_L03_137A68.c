/* func_L03_137A68 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the trigger volume that contains a point. Returns the last record
 * whose volume contains the point, or null.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_059840.c.
 */

struct Ent {
    void *h;
    int pad_04;
    struct Ent *next;
};
struct Item {
    char pad_00[2];
    unsigned char kind;
    char pad_03;
    struct Ent *ent;
};
struct Rec { char pad_00[0x68]; };

extern struct Rec G_dynaGrid[2];
extern struct Item **g_dynaGridResults;
extern struct Ent *g_grindrail;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(struct Item **list, struct Rec *r, float *o, float *o2, int a, int b);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(void *h, float *o);

static __inline__ void Pick(struct Ent **best, struct Ent *e, float *o)
{
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(e->h, o)) {
        *best = e;
    }
}

struct Ent *func_L03_137A68(float *o)
{
    struct Item **list;
    struct Item **p;
    struct Item **end;
    struct Item **base;
    int n;
    struct Rec *r;
    struct Ent *best;
    int spare[4]; /* unused; the retail frame reserves these 16 bytes */
    struct Ent *e;

    best = 0;
    list = g_dynaGridResults;
    r = G_dynaGrid;
    do {
        list += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(list, r, o, o, 0x1FFF, 0x1430);
        r++;
    } while (r < G_dynaGrid + 2);
    base = g_dynaGridResults;
    n = list - base;
    p = base;
    end = p + n;
    for (; p != end; p++) {
        if ((*p)->kind == 7) {
            Pick(&best, (*p)->ent, o);
        }
    }
    for (e = g_grindrail; e != 0; e = e->next) {
        Pick(&best, e, o);
    }
    return best;
}
