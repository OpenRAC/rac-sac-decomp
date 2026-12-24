/* PAR_UpdateOnly__F10DRAW_LayerT0 -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the active particle node table and, for each node whose layer falls
 * in the requested range, runs its update callback over the list.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/01_pokitaru/ENGINE/par/LEVEL_01_0978C8.c.
 */

struct Particle;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x0 */
    struct PAR_Group *next;         /* 0x4 */
    union {
        struct {
            struct PAR_Group *outer_next;       /* 0x8 */
            struct PAR_Group *outer_previous;   /* 0xC */
        } head;
        struct {
            struct Particle *records;
            unsigned short first;
            unsigned short count;
        } batch;
    } links;
} PAR_Group;

struct Node {
    unsigned int w;             /* 0x00: low 5 bits are the layer */
    int pad4[2];               /* 0x04 */
    void (*fn)(struct PAR_Group *l);    /* 0x0C */
    char pad10[4];              /* 0x10 */
    struct PAR_Group head;      /* 0x14 */
    char pad24[8];              /* 0x24 */
};

extern char D_L01_0032240C[];
extern void func_L01_05FA20(struct Node *n, struct PAR_Group *l);

void PAR_UpdateOnly__F10DRAW_LayerT0(int lo, int hi)
{
    unsigned short *p;
    unsigned short *end;
    char *g = D_L01_0032240C;

    p = (unsigned short *)(g + 0x2E04);
    end = p + *(int *)(g + 0x3004);
    for (; p != end; p++) {
        struct Node *n = (struct Node *)(g + *p * 0x2C);
        struct PAR_Group *l = &n->head;
        int type;
        int below;
        int above;
        if (l->next == l && l->links.head.outer_previous == l) {
            continue;
        }
        type = n->w & 0x1F;
        below = type < lo;
        above = hi < type;
        if (above | below) {
            continue;
        }
        {
            void (*fn)(struct PAR_Group *) = n->fn;
            struct PAR_Group *stop = l;
            do {
                struct PAR_Group *next = l->links.head.outer_previous;
                if (l->next != l) {
                    fn(l);
                    func_L01_05FA20(n, l);
                }
                l = next;
            } while (l != stop);
        }
    }
}
