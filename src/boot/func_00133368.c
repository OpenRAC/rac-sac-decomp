/* func_00133368 -- 364 bytes.
 *
 * A function of the boot executable at 0x00133368; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates and constructs a system object and stores its address in *out.
 * Returns 37 when out is null and 43 when no object could be made. The object
 * takes the first number from 1 to 15 that no object of the circular list
 * uses, and joins the list after its head; when all are taken it is released
 * again and 43 is returned, with *out still holding its address. The table of
 * used numbers has 16 entries, of which only the first 15 are searched.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
    struct Link *prev;     /* 0x4 */
} Link;

typedef struct {
    Link link;             /* 0x000 */
    char pad_008[0x898];
    int index;             /* 0x8A0 */
    char pad_8A4[0x5D4];
} System;                  /* 0xE78 */

typedef struct {
    Link *list;            /* 0x0 */
    void *pool;            /* 0x4 */
} GlobalState;

extern GlobalState *D_001B7E50;
extern const char D_002004B0[];

extern void *func_00139130(void *pool, int size, const char *file, int line,
                           unsigned int flags);
extern void func_00138FD8(void *pool, void *block, const char *file, int line,
                          unsigned int flags);
extern System *func_00157B20(System *self);
extern void *func_001848AC(void *dest, int value, unsigned int size);

static __inline__ void AddAfter(Link *node, Link *head)
{
    node->next = head->next;
    node->prev = head;
    node->next->prev = node;
    node->prev->next = node;
}

int func_00133368(System **out)
{
    System *system;
    Link *link;
    int used[16];
    int i;

    if (!out)
        return 37;

    system = func_00139130(D_001B7E50->pool, sizeof(System), D_002004B0, 247,
                           0);
    if (system)
        system = func_00157B20(system);
    *out = system;
    if (!system)
        return 43;

    func_001848AC(used, 0, sizeof(used));
    for (link = D_001B7E50->list->next; link != D_001B7E50->list;
         link = link->next)
        used[((System *)link)->index - 1] = 1;

    for (i = 0; i < 15; i++) {
        if (!used[i]) {
            system->index = i + 1;
            break;
        }
    }
    if (i == 15) {
        func_00138FD8(D_001B7E50->pool, system, D_002004B0, 272, 0);
        return 43;
    }

    AddAfter(&system->link, D_001B7E50->list);
    return 0;
}
