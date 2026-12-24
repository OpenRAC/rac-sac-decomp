/* func_0014B6C8 -- 248 bytes.
 *
 * A function of the boot executable at 0x0014B6C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates the channel array of a slot and gives every channel its default
 * properties. Returns 70 for a bad slot number, 31 without a system, 43 when
 * the memory is missing and 79 in the other cases, success included.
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

typedef struct {
    int field_00;
    void *pool; /* 0x04 */
} Memory;

extern Memory *D_001B7E50;
extern const char D_00201058[];
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_0014BB30(Group *self, int index, int channel);
extern int func_0014BD20(Group *self, int index, int channel);

int func_0014B6C8(Group *self, unsigned int index)
{
    int i;

    if (index >= 4)
        return 70;
    if (self->system == 0)
        return 31;
    if (self->slots[index].channels == 0) {
        self->slots[index].channels = func_00139130(D_001B7E50->pool,
            self->system->channelCount * sizeof(Channel), D_00201058, 269, 0);
        if (self->slots[index].channels == 0)
            return 43;
        for (i = 0; i < self->system->channelCount; i++) {
            func_0014BB30(self, index, i);
            func_0014BD20(self, index, i);
        }
    }
    return 79;
}
