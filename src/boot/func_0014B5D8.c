/* func_0014B5D8 -- 236 bytes.
 *
 * A function of the boot executable at 0x0014B5D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases the channel arrays and units of the four slots, takes the group
 * out of its list and, when asked, frees the group itself. Returns 0.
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
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0014B7C0(Group *self, unsigned int index);

int func_0014B5D8(Group *self, int freeSelf)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (self->slots[i].channels != 0) {
            func_00138FD8(D_001B7E50->pool, self->slots[i].channels, D_00201058, 197, 0);
            self->slots[i].channels = 0;
        }
        func_0014B7C0(self, i);
    }
    self->prev->next = self->next;
    self->next->prev = self->prev;
    self->prev = self;
    self->next = self;
    self->data = 0;
    if (freeSelf)
        func_00138FD8(D_001B7E50->pool, self, D_00201058, 230, 0);
    return 0;
}
