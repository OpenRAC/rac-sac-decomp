/* func_001701D0 -- 92 bytes.
 *
 * A function of the boot executable at 0x001701D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs a stream: runs the base constructor, sets the virtual table,
 * empties the list node at 0x138 and gives the fields their first values.
 * Returns the object.
 */

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct {
    void *next;
    void *prev;
    void *data;
} Node;

typedef struct {
    char pad_000[0x80];
    void *parts;          /* 0x080 */
    char pad_084[0xAC];
    VirtualEntry *vtable; /* 0x130 */
    int active;           /* 0x134 */
    Node node;            /* 0x138 */
    void *attached;       /* 0x144 */
    void *sound;          /* 0x148 */
    unsigned int current; /* 0x14C */
    int field_150;
    int loopsLeft;        /* 0x154 */
    int field_158;
} Stream;

extern VirtualEntry D_002028D0[];

extern Stream *func_0014E898(Stream *self);
extern void func_0013DA78(Node *node);

Stream *func_001701D0(Stream *self)
{
    func_0014E898(self);
    self->vtable = D_002028D0;
    func_0013DA78(&self->node);
    self->current = 0;
    self->parts = 0;
    self->attached = 0;
    self->field_158 = 0;
    self->loopsLeft = -1;
    self->field_150 = 1;
    return self;
}
