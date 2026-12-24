/* func_0016C6B0 -- 420 bytes.
 *
 * A function of the boot executable at 0x0016C6B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Removes the entry with the given number. The three kinds of entries are
 * searched one after the other, 67 meaning not found: the entry is taken out of
 * its circular list and given back to the pool. Returns the result of the last
 * search.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
    struct Link *prev;     /* 0x4 */
    void *data;            /* 0x8 */
} Link;

typedef struct SortedLink {
    struct SortedLink *next;     /* 0x0 */
    struct SortedLink *prev;     /* 0x4 */
    void *data;                  /* 0x8 */
    unsigned int priority;       /* 0xC */
} SortedLink;

typedef struct {
    char pad_00[0x34];
    Link link;             /* 0x34 */
} EntryA;

typedef struct {
    char pad_00[0x30];
    SortedLink link;       /* 0x30 */
} EntryB;

typedef struct {
    char pad_00[0x5C];
    Link link;             /* 0x5C */
} EntryC;

typedef struct {
    int unk_00;            /* 0x0 */
    void *pool;            /* 0x4 */
} GlobalState;

extern GlobalState *D_001B7E50;
extern const char D_00202428[];

extern int func_0016D988(void *self, unsigned int id, EntryA **entry);
extern int func_0016D8E8(void *self, unsigned int id, EntryB **entry);
extern int func_0016D938(void *self, unsigned int id, EntryC **entry);
extern void func_00138FD8(void *pool, void *block, const char *file, int line,
                          unsigned int type);

static __inline__ void RemoveLink(Link *link)
{
    link->prev->next = link->next;
    link->next->prev = link->prev;
    link->prev = link;
    link->next = link;
    link->data = 0;
}

static __inline__ void RemoveSortedLink(SortedLink *link)
{
    link->prev->next = link->next;
    link->next->prev = link->prev;
    link->prev = link;
    link->next = link;
    link->data = 0;
    link->priority = 0xFFFFFFFF;
}

int func_0016C6B0(void *self, unsigned int id)
{
    EntryA *a;
    EntryB *b;
    EntryC *c;
    int result;

    result = func_0016D988(self, id, &a);
    if (result == 0) {
        RemoveLink(&a->link);
        func_00138FD8(D_001B7E50->pool, a, D_00202428, 580, 0);
        return 0;
    }
    if (result == 67) {
        result = func_0016D8E8(self, id, &b);
        if (result == 0) {
            RemoveSortedLink(&b->link);
            func_00138FD8(D_001B7E50->pool, b, D_00202428, 595, 0);
        } else if (result == 67) {
            result = func_0016D938(self, id, &c);
            if (result == 0) {
                RemoveLink(&c->link);
                func_00138FD8(D_001B7E50->pool, c, D_00202428, 619, 0);
            }
        }
    }
    return result;
}
