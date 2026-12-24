/* func_00163F70 -- 180 bytes.
 *
 * A function of the boot executable at 0x00163F70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the argument to func_001494C8 with 7 and field 0x8C, then to the file of
 * the stream through its virtual table and to the callback at 0xB4, stopping at
 * the first nonzero result. Two small functions follow: each makes a list node
 * point to itself in both directions and clears its data, and the second also
 * sets the priority to 0xFFFFFFFF.
 */

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)(void *self, void *argument);
} VirtualEntry;

typedef struct File {
    char unk_00[0x194];
    VirtualEntry *vtable; /* 0x194 */
} File;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0x58];
    int field_8C;                            /* 0x8C */
    char pad_90[0x24];
    int (*callback_B4)(PluginState *plugin, void *argument); /* 0xB4 */
    char pad_B8[0x44];
    File *file;                              /* 0xFC */
} Stream;

typedef struct ListNode {
    struct ListNode *next;     /* 0x00 */
    struct ListNode *previous; /* 0x04 */
    void *data;                /* 0x08 */
    unsigned int priority;     /* 0x0C */
} ListNode;

extern void func_001494C8(void *argument, int kind, int value);

int func_00163F70(Stream *self, void *argument)
{
    func_001494C8(argument, 7, self->field_8C);
    if (self->file != 0) {
        int result = self->file->vtable[2].function((char *)self->file + self->file->vtable[2].delta, argument);
        if (result != 0) {
            return result;
        }
    }
    if (self->callback_B4 != 0) {
        int result = self->callback_B4(&self->plugin, argument);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

void func_00163FF8(ListNode *self)
{
    self->next = self;
    self->previous = self;
    self->data = 0;
}

void func_00164008(ListNode *self)
{
    self->next = self;
    self->previous = self;
    self->priority = 0xFFFFFFFF;
    self->data = 0;
}
