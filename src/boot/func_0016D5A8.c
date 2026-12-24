/* func_0016D5A8 -- 324 bytes.
 *
 * A function of the boot executable at 0x0016D5A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers a description: allocates a 164-byte copy, fills it from the one
 * given, gives it the next handle and appends it to the list at offset 0x234.
 * The handle is also stored through the third argument when there is one.
 * Returns 0, 37 without a description, or 43 when no memory is left. The
 * retail code tests the new block for null twice, before and after its list
 * node is constructed, and so does this.
 */

typedef struct Pool Pool;

typedef struct Global {
    int unk_00;
    Pool *pool;                 /* 0x04 */
} Global;

typedef struct Node {
    struct Node *next;          /* 0x0 */
    struct Node *previous;      /* 0x4 */
    void *data;                 /* 0x8 */
} Node;

typedef struct Settings {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2C;
    int unk_30;
} Settings;                     /* 0x34 */

typedef struct Description {
    Settings settings;          /* 0x00 */
    Node node;                  /* 0x34 */
    int unk_40;
    unsigned int size;          /* 0x44 */
    int unk_48;
    unsigned int handle;        /* 0x4C */
    char pad_50[0x50];
    int unk_A0;
} Description;                  /* 0xA4 */

typedef struct Factory {
    char pad_000[0x234];
    Node list;                  /* 0x234 */
    char pad_240[0x68];
    unsigned int nextHandle;    /* 0x2A8 */
} Factory;

extern Global *D_001B7E50;
extern const char D_00202428[];

extern void *func_00139130(Pool *pool, int size, const char *file, int line, int type);
extern void func_0013DA78(Node *node);

static __inline__ void InsertBefore(Node *node, Node *position)
{
    node->previous = position->previous;
    node->next = position;
    position->previous = node;
    node->previous->next = node;
}

static __inline__ Description *Construct(Description *self)
{
    if (self) {
        func_0013DA78(&self->node);
    }
    return self;
}

int func_0016D5A8(Factory *self, Settings *settings, unsigned int *handle)
{
    Description *description;

    if (!settings) return 37;
    description = func_00139130(D_001B7E50->pool, sizeof(Description), D_00202428, 1007, 0);
    description = Construct(description);
    if (!description) return 43;
    description->settings.unk_00 = settings->unk_00;
    description->settings.unk_04 = settings->unk_04;
    description->settings.unk_08 = settings->unk_08;
    description->settings.unk_0C = settings->unk_0C;
    description->settings.unk_10 = settings->unk_10;
    description->settings.unk_18 = settings->unk_18;
    description->settings.unk_1C = settings->unk_1C;
    description->settings.unk_20 = settings->unk_20;
    description->settings.unk_24 = settings->unk_24;
    description->settings.unk_28 = settings->unk_28;
    description->settings.unk_2C = settings->unk_2C;
    description->settings.unk_30 = settings->unk_30;
    description->unk_40 = 1;
    description->size = 248;
    description->unk_48 = 0;
    description->unk_A0 = 0;
    description->handle = self->nextHandle++;
    InsertBefore(&description->node, &self->list);
    if (handle) *handle = description->handle;
    return 0;
}
