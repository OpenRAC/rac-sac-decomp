/* func_00143E58 -- 164 bytes.
 *
 * A function of the boot executable at 0x00143E58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs a channel with its number and its system: its own list node, the
 * nodes at 0x10 and 0x94, its method table and its first values. The first
 * handle holds the number of the system, the one of the channel and the serial
 * number 1, and is stored in both fields. Returns the channel.
 */

typedef struct Node {
    int field_00[4];
} Node;
typedef struct System {
    char pad_00[0x8A0];
    int id;
} System;
typedef struct Channel {
    Node node;
    Node unk_10;
    int index;
    char pad_24[0x4];
    unsigned int baseHandle;
    System *system;
    char pad_30[0x44];
    unsigned int handle;
    char pad_78[0x1C];
    Node unk_94;
    char pad_A4[0x114];
    const void *methods;
} Channel;
extern const char D_00200790[];
extern void func_0013DA78(Node *node);
extern void func_00145588(Node *node);
extern int func_0013F9B0(Channel *self);

static __inline__ Node *ConstructNode(Node *node)
{
    func_0013DA78(node);
    func_00145588(node);
    return node;
}

Channel *func_00143E58(Channel *self, int index, System *system)
{
    func_0013DA78(&self->node);
    self->methods = D_00200790;
    ConstructNode(&self->unk_10);
    func_0013DA78(&self->unk_94);
    func_0013F9B0(self);
    self->index = index;
    self->system = system;
    self->handle = (system->id << 28) | ((index << 16) & 0xFFF0000) | 1;
    self->baseHandle = self->handle;
    return self;
}
