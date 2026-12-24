/* func_00143DF8 -- 96 bytes.
 *
 * A function of the boot executable at 0x00143DF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs a channel: its own list node, the nodes at 0x10 and 0x94, its
 * method table and its first values. Returns the channel.
 */

typedef struct Node {
    int field_00[4];
} Node;
typedef struct Channel {
    Node node;
    Node unk_10;
    char pad_20[0x74];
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

Channel *func_00143DF8(Channel *self)
{
    func_0013DA78(&self->node);
    self->methods = D_00200790;
    ConstructNode(&self->unk_10);
    func_0013DA78(&self->unk_94);
    func_0013F9B0(self);
    return self;
}
