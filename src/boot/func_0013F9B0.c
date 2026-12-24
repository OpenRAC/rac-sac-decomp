/* func_0013F9B0 -- 328 bytes.
 *
 * A function of the boot executable at 0x0013F9B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the fields of a channel to their first values: no voices, no system,
 * no callback, its levels and other factors at 1.0, unk_0D0 at 44100.0,
 * unk_168 at 1000000000.0 and an empty list node that points to itself.
 * Returns 0.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

typedef struct Channel {
    char pad_000[0x20];
    int unk_020;
    char pad_024[0x4];
    int unk_028;
    void *system;           /* 0x02C */
    int realCount;          /* 0x030 */
    void *reals[16];        /* 0x034 */
    unsigned int handle;    /* 0x074 */
    int flags;              /* 0x078 */
    char pad_07C[0x4];
    int unk_080;
    unsigned int unk_084;
    char pad_088[0xC];
    Node node;              /* 0x094 */
    float unk_0A0;
    float unk_0A4;
    int unk_0A8;
    char pad_0AC[0x4];
    int unk_0B0;
    int unk_0B4;
    char pad_0B8[0x10];
    float unk_0C8;
    float unk_0CC;
    float unk_0D0;
    float unk_0D4;
    float unk_0D8;
    float unk_0DC;
    float unk_0E0;
    float unk_0E4;
    float unk_0E8;
    float unk_0EC;
    float unk_0F0;
    float unk_0F4;
    float levels[16];       /* 0x0F8 */
    float *matrix;
    float unk_13C;
    float unk_140;
    float unk_144;
    float unk_148[3];
    float unk_154[3];
    char pad_160[0x4];
    float unk_164;
    float unk_168;
    float unk_16C;
    char pad_170[0x18];
    float unk_188;
    char pad_18C[0x14];
    int unk_1A0;
    int unk_1A4;
    char pad_1A8[0xC];
    void *callback;         /* 0x1B4 */
} Channel;

static __inline__ void InitNode(Node *node)
{
    node->next = node;
    node->prev = node;
    node->data = 0;
}

int func_0013F9B0(Channel *self)
{
    int i;
    self->system = 0;
    self->handle = 0;
    self->unk_028 = 0;
    self->callback = 0;
    for (i = 0; i < 16; i++) self->reals[i] = 0;
    for (i = 0; i < 16; i++) self->levels[i] = 1.0f;
    self->unk_020 = 0;
    self->realCount = 1;
    self->unk_080 = 128;
    self->unk_084 = 0xFFFFFFFF;
    self->unk_0D0 = 44100.0f;
    self->unk_168 = 1000000000.0f;
    self->unk_0CC = 1.0f;
    self->unk_0A0 = 1.0f;
    self->unk_0A4 = 1.0f;
    self->unk_0D4 = 0.0f;
    self->unk_0D8 = 1.0f;
    self->unk_0DC = 1.0f;
    self->unk_0E0 = 1.0f;
    self->unk_0E4 = 1.0f;
    self->unk_0E8 = 1.0f;
    self->unk_0EC = 1.0f;
    self->unk_0F0 = 1.0f;
    self->unk_0F4 = 1.0f;
    self->matrix = 0;
    self->unk_140 = 1.0f;
    self->unk_144 = 1.0f;
    self->unk_16C = 1.0f;
    self->unk_188 = 0.0f;
    self->unk_13C = 1.0f;
    self->unk_148[0] = 0.0f;
    self->unk_148[1] = 0.0f;
    self->unk_148[2] = 0.0f;
    self->unk_154[0] = 0.0f;
    self->unk_154[1] = 0.0f;
    self->unk_154[2] = 0.0f;
    self->unk_164 = 1.0f;
    self->unk_1A0 = 0;
    self->unk_1A4 = 0;
    self->flags = 0;
    self->unk_0C8 = 1.0f;
    self->unk_0A8 = 0;
    self->unk_0B4 = 0;
    self->unk_0B0 = 0;
    InitNode(&self->node);
    return 0;
}
