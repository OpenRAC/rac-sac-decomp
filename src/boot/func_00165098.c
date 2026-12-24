/* func_00165098 -- 636 bytes.
 *
 * A function of the boot executable at 0x00165098; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases what the object owns. When it has a counted block whose count is
 * not 0, only the count goes down; at 0 the three buffers are freed and the
 * block is unlinked from its list and freed. Without a block the buffers are
 * freed directly. Then frees the remaining buffers, clears their fields and
 * calls virtual function 1 of the object at 0x154. Returns 0.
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

typedef struct Decoder Decoder;

typedef struct VirtualEntry {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    int (*func)(void *self);    /* 0x04 */
} VirtualEntry;

struct Decoder {
    char pad_00[0x18];
    VirtualEntry *vtable;       /* 0x18 */
    char pad_1C[0xB4];
    void *unk_D0;               /* 0xD0 */
    char pad_D4[0x28];
    void *file;                 /* 0xFC */
};

typedef struct Codec {
    char pad_00[0xD0];
    void *unk_D0;               /* 0x0D0 */
    int unk_D4;                 /* 0x0D4 */
    int unk_D8;                 /* 0x0D8 */
    void *unk_DC;               /* 0x0DC */
    int unk_E0;                 /* 0x0E0 */
    int unk_E4;                 /* 0x0E4 */
    char pad_E8[0x50];
    void *unk_138;              /* 0x138 */
    void *unk_13C;              /* 0x13C */
    void *unk_140;              /* 0x140 */
    void *unk_144;              /* 0x144 */
    int unk_148;                /* 0x148 */
    Shared *shared;             /* 0x14C */
    void *unk_150;              /* 0x150 */
    Decoder *decoder;           /* 0x154 */
} Codec;

typedef struct Global {
    int unk_00;                 /* 0x00 */
    void *pool;                 /* 0x04 */
} Global;

extern Global *D_001B7E50;
extern const char D_00201C58[];
extern void func_00138FD8(void *pool, void *block, const char *file, int line, int flags);

#define FREE(block, line) func_00138FD8(D_001B7E50->pool, block, D_00201C58, line, 0)

static __inline__ void Unlink(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

int func_00165098(Codec *self)
{
    if (self->shared) {
        if (self->shared->count == 0) {
            if (self->unk_140) {
                FREE(self->unk_140, 1350);
                self->unk_140 = 0;
            }
            if (self->unk_138) {
                FREE(self->unk_138, 1356);
                self->unk_138 = 0;
            }
            if (self->unk_13C) {
                FREE(self->unk_13C, 1361);
                self->unk_13C = 0;
            }
            Unlink(&self->shared->node);
            FREE(self->shared, 1367);
            self->shared = 0;
        } else {
            self->shared->count--;
        }
    } else {
        if (self->unk_140) {
            FREE(self->unk_140, 1379);
            self->unk_140 = 0;
        }
        if (self->unk_138) {
            FREE(self->unk_138, 1385);
            self->unk_138 = 0;
        }
        if (self->unk_13C) {
            FREE(self->unk_13C, 1390);
            self->unk_13C = 0;
        }
    }
    if (self->unk_150) {
        FREE(self->unk_150, 1399);
        self->unk_150 = 0;
    }
    if (self->unk_144) {
        FREE(self->unk_144, 1405);
        self->unk_144 = 0;
    }
    if (self->unk_DC) {
        FREE(self->unk_DC, 1411);
        self->unk_DC = 0;
        self->unk_D8 = 0;
    }
    self->unk_E4 = 0;
    if (self->unk_D0) {
        FREE(self->unk_D0, 1418);
        self->unk_D0 = 0;
    }
    self->unk_D4 = 0;
    if (self->decoder) {
        self->decoder->unk_D0 = 0;
        self->decoder->file = 0;
        self->decoder->vtable[1].func((char *)self->decoder + self->decoder->vtable[1].delta);
    }
    return 0;
}
