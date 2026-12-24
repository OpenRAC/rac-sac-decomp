/* func_0014BD58 -- 112 bytes.
 *
 * A function of the boot executable at 0x0014BD58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the position (optional) and the two distances of the group, keeps the
 * near distance from exceeding the far one, stores their difference and marks the
 * group active. The far distance is first raised to the near one and then
 * replaced by the argument. Returns 0.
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

int func_0014BD58(Group *self, const Vec3 *position, float minDistance, float maxDistance)
{
    if (position)
        self->position = *position;
    self->active = 1;
    self->minDistance = minDistance;
    if (self->maxDistance < minDistance)
        self->maxDistance = minDistance;
    self->maxDistance = maxDistance;
    if (self->minDistance > maxDistance)
        self->minDistance = maxDistance;
    self->range = self->maxDistance - self->minDistance;
    return 0;
}
