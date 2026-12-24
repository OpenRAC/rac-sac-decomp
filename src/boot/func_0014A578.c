/* func_0014A578 -- 108 bytes.
 *
 * A function of the boot executable at 0x0014A578; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Three functions. The first gives the object back to the pool held by the
 * global object with func_00138FD8, passing a text and the number 30, and
 * returns 0. The second makes a list node point to itself in both
 * directions and clears its value; the third does the same and sets one
 * more word to -1.
 */

typedef struct {
    int field_00;
    void *pool;             /* 0x04 */
} System;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    struct Node *prev;      /* 0x04 */
    void *data;             /* 0x08 */
} Node;

typedef struct {
    Node node;              /* 0x00 */
    unsigned int field_0C;  /* 0x0C */
} NumberedNode;

extern System *D_001B7E50;
extern const char D_00200F28[];

extern void func_00138FD8(void *pool, void *memory, const char *file, int line, unsigned int type);

int func_0014A578(void *self)
{
    func_00138FD8(D_001B7E50->pool, self, D_00200F28, 30, 0);
    return 0;
}

void func_0014A5B8(Node *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}

void func_0014A5C8(NumberedNode *self)
{
    self->node.data = 0;
    self->node.next = &self->node;
    self->node.prev = &self->node;
    self->field_0C = 0xFFFFFFFF;
}
