/* TriggerCollection_GetOffscreenPointInside__FP4MobyP4VEC3 -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the centre of a random trigger of the collection that the camera does
 * not see, or of the first trigger when all of them are visible.
 */

typedef struct {
    float x, y, z;
} VEC3;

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
extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);
extern void TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(const struct Trigger *trigger, void *center);

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomRange(int low, int high)
{
    return low + RandomIndex(high - low);
}

static __inline__ int HasFlag(int flag, int mask)
{
    return (mask & flag) != 0;
}

void TriggerCollection_GetOffscreenPointInside__FP4MobyP4VEC3(Moby *moby, VEC3 *out)
{
    Params *params = moby->params;
    int hiddenCount;
    int hiddenMask;
    int i;

    if (params == 0) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    hiddenCount = 0;
    hiddenMask = 0;
    for (i = 0; i < moby->count; i++) {
        TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(params->triggers[i], out);
        if (!DISPLAY_IsSphereVisible__FPC4VEC3f(out, 0.1f)) {
            hiddenCount++;
            hiddenMask += 1 << i;
        }
    }
    TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(params->triggers[0], out);
    if (hiddenCount != 0) {
        int skip = RandomRange(0, hiddenCount - 1);
        int j;

        for (j = 0; j < moby->count; j++) {
            if (HasFlag(1 << j, hiddenMask)) {
                if (skip == 0) {
                    TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(params->triggers[j], out);
                    return;
                }
                skip--;
            }
        }
    }
}
