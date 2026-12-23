/* GRINDRAIL_DestroyHudTrigger__FP27GRINDRAIL_HudTriggerContextPC7Trigger -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a grind rail's help trigger out of the dynamic grid it was placed in.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridIntersectResult {
    unsigned short index; /* 0x0 */
    unsigned char type;   /* 0x2 */
    unsigned char grid;   /* 0x3 */
    void *owner;          /* 0x4 */
} WorldGridIntersectResult;

typedef struct GRINDRAIL_HudTriggerContext {
    const Trigger *trigger; /* 0x0 */
    const Moby *moby;       /* 0x4 */
    union {
        WorldGridIntersectResult link;
        struct GRINDRAIL_HudTriggerContext *next;
    } u; /* 0x8 */
} GRINDRAIL_HudTriggerContext;

extern WorldGrid G_dynaGrid[];
extern short TRIGGER_GetGridBound__FP4VEC3T0PC7Trigger(VEC3 *min, VEC3 *max, const Trigger *trigger);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void RemoveLink(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

void GRINDRAIL_DestroyHudTrigger__FP27GRINDRAIL_HudTriggerContextPC7Trigger(GRINDRAIL_HudTriggerContext *context,
    const Trigger *trigger)
{
    VEC3 min;
    VEC3 max;

    if (TRIGGER_GetGridBound__FP4VEC3T0PC7Trigger(&min, &max, trigger) != -1) {
        RemoveLink(&G_dynaGrid[context->u.link.grid], &context->u.link);
    }
}
