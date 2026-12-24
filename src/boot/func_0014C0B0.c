/* func_0014C0B0 -- 356 bytes.
 *
 * A function of the boot executable at 0x0014C0B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Computes two gains from the distance between a point and the group; both
 * results are optional. An inactive group gives 1 for both. Between the near
 * and the far distance the second gain falls linearly and the first one as a
 * power of ten.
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

extern float sqrtf(float x);
extern float func_0017B200(float base, float exponent);

void func_0014C0B0(Group *self, const Vec3 *point, float *first, float *second)
{
    Vec3 delta;
    float distance;
    float a;
    float b;

    if (!self->active) {
        if (first)
            *first = 1.0f;
        if (second)
            *second = 1.0f;
        return;
    }
    delta.x = point->x - self->position.x;
    delta.y = point->y - self->position.y;
    delta.z = point->z - self->position.z;
    distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    if (distance <= self->minDistance) {
        a = b = 1.0f;
    } else if (distance >= self->maxDistance) {
        a = b = 0.0f;
    } else if (self->range <= 0.0f) {
        a = b = 1.0f;
    } else {
        float t = (distance - self->minDistance) / self->range;

        b = 1.0f - t;
        a = func_0017B200(10.0f, t * -3.0f);
    }
    if (first)
        *first = a;
    if (second)
        *second = b;
}
