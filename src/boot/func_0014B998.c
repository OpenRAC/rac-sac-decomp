/* func_0014B998 -- 404 bytes.
 *
 * A function of the boot executable at 0x0014B998; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the properties and the data pointer of one channel of a slot; both
 * are optional. The slot bits of the stored flags are replaced by the bit of
 * this slot. Returns 70 for a bad or empty slot, 37 for a bad channel number
 * and 0 on success.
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

int func_0014B998(Group *self, int index, int channel, const ChannelProps *props, void *data)
{
    if (index < 0 || index >= 4 || self->slots[index].channels == 0)
        return 70;
    if (channel >= 0 && channel < self->system->channelCount) {
        if (props) {
            self->slots[index].channels[channel].props = *props;
            self->slots[index].channels[channel].props.flags &= ~0xF0;
            self->slots[index].channels[channel].props.flags |= 0x10 << index;
        }
        if (data)
            self->slots[index].channels[channel].data = data;
    } else {
        return 37;
    }
    return 0;
}
