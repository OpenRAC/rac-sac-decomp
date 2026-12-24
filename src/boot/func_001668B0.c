/* func_001668B0 -- 348 bytes.
 *
 * A function of the boot executable at 0x001668B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the sizes of the memory blocks the object owns to entry 7 of the
 * tracker, through func_001494C8: the tables with one word per entry, the block
 * whose size is at 0x110, the decoder object and its buffer, two more buffers,
 * and 0x4C bytes for each node of the list at 0x001B7F18. Returns 0. As in the
 * original, the first two tests add the same size, one for each kind of table.
 */

typedef struct Node {
    struct Node *next;          /* 0x00 */
    struct Node *prev;          /* 0x04 */
    void *data;                 /* 0x08 */
} Node;

typedef struct Shared {
    Node node;                  /* 0x00 */
    char pad_0C[0x3C];
    int count;                  /* 0x48 */
} Shared;

typedef struct Decoder {
    char pad_00[0x40];
    void *unk_40;               /* 0x040 */
    char pad_44[0x2A0];
} Decoder;

typedef struct Codec {
    char pad_00[0xD0];
    void *unk_D0;               /* 0x0D0 */
    int unk_D4;                 /* 0x0D4 */
    int unk_D8;                 /* 0x0D8 */
    void *unk_DC;               /* 0x0DC */
    int unk_E0;                 /* 0x0E0 */
    int unk_E4;                 /* 0x0E4 */
    char pad_E8[0x24];
    int entryCount;             /* 0x10C */
    int unk_110;                /* 0x110 */
    char pad_114[0x24];
    void *unk_138;              /* 0x138 */
    void *unk_13C;              /* 0x13C */
    void *unk_140;              /* 0x140 */
    void *unk_144;              /* 0x144 */
    int unk_148;                /* 0x148 */
    Shared *shared;             /* 0x14C */
    void *unk_150;              /* 0x150 */
    Decoder *decoder;           /* 0x154 */
} Codec;

extern Node D_001B7F18;

extern void func_001494C8(int *values, int index, int delta);

int func_001668B0(Codec *self, int *tracker)
{
    Node *node;

    if (self->unk_13C) {
        func_001494C8(tracker, 7, self->entryCount * 4);
    } else if (self->unk_138) {
        func_001494C8(tracker, 7, self->entryCount * 4);
    }
    func_001494C8(tracker, 7, self->unk_110);
    if (self->unk_144) {
        func_001494C8(tracker, 7, self->entryCount * 4);
    }
    if (self->decoder) {
        func_001494C8(tracker, 7, sizeof(Decoder));
        if (self->decoder->unk_40) {
            func_001494C8(tracker, 7, 0x128);
        }
    }
    if (self->unk_D0) {
        func_001494C8(tracker, 7, self->unk_D4);
    }
    if (self->unk_DC) {
        func_001494C8(tracker, 7, self->unk_E4 + 16);
    }
    if (self->unk_150) {
        func_001494C8(tracker, 7, self->entryCount * 4);
    }
    for (node = D_001B7F18.next; node != &D_001B7F18; node = node->next) {
        func_001494C8(tracker, 7, sizeof(Shared));
    }
    return 0;
}
