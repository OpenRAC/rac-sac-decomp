/* func_0014C4B8 -- 320 bytes.
 *
 * A function of the boot executable at 0x0014C4B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory used by the units and channel arrays of the four slots to a
 * table; without a table the counting marks are cleared instead. Returns the
 * first error or 0. The span also holds a small function that empties a list
 * node.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct {
    char pad_00[0x18];
    VirtualEntry *vtable; /* 0x18 */
    char pad_1C[0xC];
    int counted; /* 0x28 */
} Unit;

typedef struct {
    unsigned int index;
    int field_04[30];
} SlotProps; /* 0x7C bytes */

typedef struct {
    int field_00[17];
    unsigned int flags; /* 0x44 */
    int field_48;
} ChannelProps; /* 0x4C bytes */

typedef struct {
    char pad_00[0x50];
    VirtualEntry *vtable; /* 0x50 */
} ChannelData;

typedef struct {
    ChannelProps props;
    ChannelData *data; /* 0x4C */
    float level; /* 0x50 */
} Channel; /* 0x54 bytes */

typedef struct {
    Unit *unit;        /* 0x00 */
    Channel *channels; /* 0x04 */
    SlotProps props;   /* 0x08 */
} Slot; /* 0x84 bytes */

typedef struct {
    char pad_000[0x154];
    int channelCount; /* 0x154 */
} System;

typedef struct Group {
    struct Group *next; /* 0x000 */
    struct Group *prev; /* 0x004 */
    void *data;         /* 0x008 */
    int field_0C;
    Slot slots[4];      /* 0x010 */
    System *system;     /* 0x220 */
    int field_224;
    int field_228;
    int field_22C;
    int active;         /* 0x230 */
    int field_234;
    int field_238;
    Vec3 position;      /* 0x23C */
    float minDistance;  /* 0x248 */
    float maxDistance;  /* 0x24C */
    float range;        /* 0x250 */
    VirtualEntry *vtable; /* 0x254 */
} Group;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

extern int func_00148CA0(Unit *unit, int *usage);
extern void func_001494C8(int *usage, int kind, int size);

static __inline__ int CountUnit(Unit *unit, int *usage)
{
    int result;

    if (usage) {
        if (!unit->counted) {
            result = func_00148CA0(unit, usage);
            if (result)
                return result;
            unit->counted = 1;
        }
    } else {
        result = func_00148CA0(unit, 0);
        if (result)
            return result;
        unit->counted = 0;
    }
    return 0;
}

int func_0014C4B8(Group *self, int *usage)
{
    int i;
    int result;

    for (i = 0; i < 4; i++) {
        Slot *slot = &self->slots[i];

        if (slot->unit) {
            result = CountUnit(slot->unit, usage);
            if (result)
                return result;
        }
        if (slot->channels) {
            ChannelData *data;

            func_001494C8(usage, 18, self->system->channelCount * sizeof(Channel));
            data = slot->channels->data;
            if (data) {
                result = data->vtable[2].func((char *)data + data->vtable[2].delta, usage);
                if (result)
                    return result;
            }
        }
    }
    return 0;
}

void func_0014C5E8(Node *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}
