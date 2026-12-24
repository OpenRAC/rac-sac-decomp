/* func_0014E898 -- 292 bytes.
 *
 * A function of the boot executable at 0x0014E898; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object: prepares the list nodes at offsets 0x000 and 0x114, sets
 * the table of methods D_00201310 and the first values, and returns the object.
 * The node at offset 0x114 is made empty a second time at the end, as in the
 * original code.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Sound {
    Node node;
    char pad_00C[0x8];
    int field_014;
    int field_018;
    int field_01C;
    char pad_020[0xC];
    int field_02C;
    int field_030;
    int field_034;
    int field_038;
    int field_03C;
    int field_040;
    float field_044;
    float field_048;
    int field_04C;
    int field_050;
    char pad_054[0x4];
    int field_058;
    int field_05C;
    int field_060;
    float field_064;
    float field_068;
    float field_06C;
    float field_070;
    float field_074;
    int field_078;
    int field_07C;
    int field_080;
    char pad_084[0x4];
    int field_088;
    int field_08C;
    int field_090;
    char pad_094[0x4];
    int field_098;
    char pad_09C[0x4];
    struct Sound *field_0A0;
    char pad_0A4[0x48];
    int field_0EC;
    char pad_0F0[0x8];
    int field_0F8;
    int field_0FC;
    int field_100;
    int field_104;
    int field_108;
    int field_10C;
    char pad_110[0x4];
    Node node_114;
    char pad_120[0x4];
    int field_124;
    int field_128;
    int field_12C;
    const void *methods;
} Sound;
extern const char D_00201310[];
extern void func_0013DA78(Node *node);

static __inline__ void InitNode(Node *node)
{
    node->next = node;
    node->prev = node;
    node->data = 0;
}

Sound *func_0014E898(Sound *self)
{
    func_0013DA78(&self->node);
    self->methods = D_00201310;
    func_0013DA78(&self->node_114);
    self->field_018 = 0;
    self->field_014 = 0;
    self->field_01C = 0;
    self->field_064 = 1.0f;
    self->field_06C = 360.0f;
    self->field_074 = 1.0f;
    self->field_040 = 1;
    self->field_068 = 10000.0f;
    self->field_070 = 360.0f;
    self->field_044 = 1.0f;
    self->field_048 = 44100.0f;
    self->field_050 = 128;
    self->field_034 = -1;
    self->field_04C = 0;
    self->field_058 = 0;
    self->field_05C = 0;
    self->field_060 = 0;
    self->field_02C = 0;
    self->field_030 = 0;
    self->field_0EC = 0;
    self->field_0F8 = 0;
    self->field_03C = 0;
    self->field_080 = 0;
    self->field_090 = 0;
    self->field_098 = 0;
    self->field_088 = 0;
    self->field_08C = 0;
    self->field_108 = 0;
    self->field_0FC = 0;
    self->field_10C = 0;
    self->field_0A0 = self;
    self->field_078 = 0;
    self->field_07C = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    self->field_124 = 0;
    self->field_128 = 0;
    self->field_12C = 0;
    self->field_038 = 0;
    InitNode(&self->node_114);
    return self;
}
