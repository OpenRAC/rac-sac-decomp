/* func_00162458 -- 120 bytes.
 *
 * A function of the boot executable at 0x00162458; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructor of a channel: constructs the base part and the two list nodes,
 * sets the virtual table, clears the 16 voices and starts with a voice count
 * of 1. Returns the channel.
 */

typedef struct Node {
    int field_00[3];
} Node;

typedef struct Channel {
    char pad_00[0x4C];
    const void *vtable;     /* 0x4C */
    Node node_50;           /* 0x50 */
    char pad_5C[0x0C];
    int field_68;           /* 0x68 */
    int field_6C;           /* 0x6C */
    Node node_70;           /* 0x70 */
    char pad_7C[0x08];
    int voiceCount;         /* 0x84 */
    void *voices[16];       /* 0x88 */
} Channel;

extern const char D_00201990[];
extern Channel *func_001726D0(Channel *self);
extern void func_0013DA78(Node *node);

Channel *func_00162458(Channel *self)
{
    int i;

    func_001726D0(self);
    func_0013DA78(&self->node_50);
    self->vtable = D_00201990;
    func_0013DA78(&self->node_70);
    for (i = 0; i < 16; i++) self->voices[i] = 0;
    self->voiceCount = 1;
    self->field_6C = 0;
    self->field_68 = 0;
    return self;
}
