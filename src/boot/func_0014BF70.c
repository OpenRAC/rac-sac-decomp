/* func_0014BF70 -- 320 bytes.
 *
 * A function of the boot executable at 0x0014BF70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a value in the group and applies the properties of the four slots
 * again, each through a local copy. The slot number is tested on each pass
 * although it is always valid, as in the game's code.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct Unit Unit;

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
    ChannelProps props;
    void *data;  /* 0x4C */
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

extern int func_0014A9E8(Group *self, SlotProps *props);

static __inline__ int GetSlotProps(Group *self, SlotProps *props)
{
    if (props == 0)
        return 37;
    if (props->index >= 4)
        return 70;
    *props = self->slots[props->index].props;
    return 0;
}

void func_0014BF70(Group *self, int value)
{
    SlotProps props;
    int i;

    self->field_22C = value;
    for (i = 0; i < 4; i++) {
        props.index = i;
        GetSlotProps(self, &props);
        func_0014A9E8(self, &props);
    }
}
