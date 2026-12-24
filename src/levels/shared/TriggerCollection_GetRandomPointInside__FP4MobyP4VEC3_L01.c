/* TriggerCollection_GetRandomPointInside__FP4MobyP4VEC3 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a random point of one of the collection's triggers, itself picked at
 * random.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

struct Trigger;

typedef struct {
    struct Trigger *triggers[0];    /* 0x00, one for each of the count triggers */
} Params;

typedef struct {
    char pad_00[0x45];
    unsigned char count;            /* 0x45 */
    char pad_46[0xE];
    Params *params;                 /* 0x54 */
} Moby;

extern int rand(void);
extern void TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(const struct Trigger *trigger, VEC4 *point);

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

void TriggerCollection_GetRandomPointInside__FP4MobyP4VEC3(Moby *moby, VEC3 *out)
{
    Params *params = moby->params;
    VEC4 point;

    TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(params->triggers[RandomIndex(moby->count)], &point);
    out->x = point.x;
    out->y = point.y;
    out->z = point.z;
}
