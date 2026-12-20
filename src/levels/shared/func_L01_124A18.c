/* func_L01_124A18 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the object's list of actor blocks and destroys every actor in each
 * block with the object's config.
 */

/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1D3A80.c. */
typedef struct Node {
    struct Node *next;
    char pad04[0xC - 4];
    char *items;
    int count;
} Node;

typedef struct {
    char pad00[8];
    Node *list;
    char pad0C[0x1C - 0xC];
    void *arg;
} Obj;

extern void LASERBOLTBASE_ActorDestroy__FP19LASERBOLTBASE_ActorPC20LASERBOLTBASE_Config(char *actor, void *config);

void func_L01_124A18(Obj *o)
{
    Node *n;
    void *arg;
    char *p;
    char *end;

    n = o->list;
    arg = o->arg;
    if (n != 0) {
        do {
            p = n->items;
            end = p + n->count * 0x34;
            do {
                LASERBOLTBASE_ActorDestroy__FP19LASERBOLTBASE_ActorPC20LASERBOLTBASE_Config(p, arg);
                p += 0x34;
            } while (p != end);
            n = n->next;
        } while (n != 0);
    }
}
