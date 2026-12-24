/* func_0013DB08 -- 104 bytes.
 *
 * A function of the boot executable at 0x0013DB08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares a new group: its own list node, its method table, the head of its
 * channel list and the start values of its levels. Returns the group.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    Node node;
    char pad_0C[0x1C];
    Node channels;
    char pad_34[8];
    float volume;
    float realVolume;
    float unk_44;
    float unk_48;
    float real_4C;
    float real_50;
    float pitch;
    float realPitch;
    char pad_5C[8];
    void *methods;
} Group;
extern void func_0013DA78(Node *node);
extern char D_00200628[];

Group *func_0013DB08(Group *self)
{
    func_0013DA78(&self->node);
    self->methods = D_00200628;
    func_0013DA78(&self->channels);
    self->volume = self->realVolume = 1.0f;
    self->pitch = self->realPitch = 1.0f;
    self->unk_44 = self->unk_48 = 0.0f;
    self->real_4C = self->real_50 = 1.0f;
    return self;
}
