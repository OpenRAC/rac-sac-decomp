/* TRIGGER_GetGridBound__FP4VEC3T0PC7Trigger -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gets the bounding box of a trigger and tells by its larger horizontal side
 * which grid it belongs to: -1 for none, 1 for the coarse one, 0 for the fine one.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

struct Trigger;

extern float g_dg_coarseGridWidth;
extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const struct Trigger *trigger, VEC3 *min, VEC3 *max);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float LargerSide(const VEC2 *v)
{
    return *Max(&v->y, &v->x);
}

int TRIGGER_GetGridBound__FP4VEC3T0PC7Trigger(VEC3 *min, VEC3 *max, const struct Trigger *trigger)
{
    VEC2 size;
    float width;

    TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(trigger, min, max);
    size.x = max->x - min->x;
    size.y = max->z - min->z;
    width = LargerSide(&size);
    if (width > g_dg_coarseGridWidth)
        return -1;
    if (width > 8.0f)
        return 1;
    return 0;
}
