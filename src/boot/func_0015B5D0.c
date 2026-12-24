/* func_0015B5D0 -- 160 bytes.
 *
 * A function of the boot executable at 0x0015B5D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a system: closes it when it is initialised, releases its plugin
 * factory, takes the system out of its list and gives its memory back to the
 * pool of the module state. Returns 0 or the error of the closing.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct ModuleState {
    void *unk_00;
    void *pool;
} ModuleState;
typedef struct System {
    Node node;
    char pad_00C[4];
    int initialised;
    char pad_014[0x6F8];
    void *factory;
} System;

extern ModuleState *D_001B7E50;
extern const char D_002015C0[];

extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0015BD50(System *self);
extern int func_0016C558(void *factory);

static __inline__ void RemoveNode(System *self)
{
    self->node.prev->next = self->node.next;
    self->node.next->prev = self->node.prev;
    self->node.prev = &self->node;
    self->node.next = &self->node;
    self->node.data = 0;
}

int func_0015B5D0(System *self)
{
    if (self->initialised) {
        int result = func_0015BD50(self);
        if (result) return result;
    }
    if (self->factory) {
        func_0016C558(self->factory);
        self->factory = 0;
    }
    RemoveNode(self);
    func_00138FD8(D_001B7E50->pool, self, D_002015C0, 4308, 0);
    return 0;
}
