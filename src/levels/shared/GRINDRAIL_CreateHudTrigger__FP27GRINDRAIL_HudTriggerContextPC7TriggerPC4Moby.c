/* GRINDRAIL_CreateHudTrigger__FP27GRINDRAIL_HudTriggerContextPC7TriggerPC4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a grind rail's help trigger in the dynamic grid that holds it, or in
 * the rail system's own list when no grid does.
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
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid,
    WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, int attributes);

typedef struct GrindRailState {
    GRINDRAIL_HudTriggerContext *hudTriggers; /* 0x0 */
} GrindRailState;

extern GrindRailState g_grindrail;

static __inline__ void InitLink(WorldGridIntersectResult *link, int type, void *owner, int grid)
{
    link->type = type;
    link->owner = owner;
    link->index = 0xFFFF;
    link->grid = grid;
}

void GRINDRAIL_CreateHudTrigger__FP27GRINDRAIL_HudTriggerContextPC7TriggerPC4Moby(GRINDRAIL_HudTriggerContext *context,
    const Trigger *trigger, const Moby *moby)
{
    VEC3 min;
    VEC3 max;
    short grid;

    context->trigger = trigger;
    context->moby = moby;
    grid = TRIGGER_GetGridBound__FP4VEC3T0PC7Trigger(&min, &max, trigger);
    if (grid == -1) {
        context->u.next = g_grindrail.hudTriggers;
        g_grindrail.hudTriggers = context;
    } else {
        InitLink(&context->u.link, 7, context, grid);
        WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], &context->u.link,
            &min, &max, 0x1430);
    }
}
