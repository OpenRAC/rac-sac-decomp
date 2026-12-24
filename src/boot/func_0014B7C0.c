/* func_0014B7C0 -- 132 bytes.
 *
 * A function of the boot executable at 0x0014B7C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001489F0 and then the seventh method of the unit of a slot, and
 * takes the unit out of the slot. Returns 70 for a bad slot number,
 * the first error of the two calls, or 0.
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

extern int func_001489F0(Unit *unit, int a, int b);

int func_0014B7C0(Group *self, unsigned int index)
{
    int result;

    if (index >= 4)
        return 70;
    if (self->slots[index].unit != 0) {
        Unit *unit;

        result = func_001489F0(self->slots[index].unit, 0, 0);
        if (result)
            return result;
        unit = self->slots[index].unit;
        result = unit->vtable[6].func((char *)unit + unit->vtable[6].delta, 1);
        if (result)
            return result;
        self->slots[index].unit = 0;
    }
    return 0;
}
