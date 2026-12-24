/* func_00169010 -- 140 bytes.
 *
 * A function of the boot executable at 0x00169010; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Unlinks the object from its list, calls func_0015CC48 on the member at 0x0C,
 * passes the pointer at 0x14C to func_0014A1E8 when it is set, and hands the
 * object to func_00138FD8 with a string and the number 311. Returns 0.
 */

typedef struct Node {
    struct Node *next;
    struct Node *previous;
    void *data;
} Node;

typedef struct Object {
    Node node;                  /* 0x000 */
    int unk_0C;                 /* 0x00C */
    char pad_10[0x124];
    int unk_134;                /* 0x134 */
    char pad_138[0x14];
    void *unk_14C;              /* 0x14C */
} Object;

typedef struct System {
    int unk_00;
    void *pool;                 /* 0x04 */
} System;

extern System *D_001B7E50;
extern const char D_00201E50[];

extern int func_0015CC48(void *member);
extern int func_0014A1E8(void *object);
extern void func_00138FD8(void *pool, void *memory, const char *file, int line, unsigned int type);

int func_00169010(Object *self)
{
    self->node.previous->next = self->node.next;
    self->node.next->previous = self->node.previous;
    self->node.previous = &self->node;
    self->node.next = &self->node;
    self->node.data = 0;
    self->unk_134 = 0;
    func_0015CC48(&self->unk_0C);
    if (self->unk_14C) {
        func_0014A1E8(self->unk_14C);
    }
    func_00138FD8(D_001B7E50->pool, self, D_00201E50, 311, 0);
    return 0;
}
