/* func_L01_118E70 -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures how far an object is above whatever lies under it, a crate or the
 * world, and returns that crate; an object already resting on a crate is
 * deactivated and taken out of the grid.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned short cell;    /* 0x00 */
    unsigned char kind;     /* 0x02 */
    unsigned char grid;     /* 0x03 */
} GridHandle;

typedef struct {
    char pad_00[8];
    unsigned short flags;   /* 0x08 */
    char pad_0A[6];
} BoundedEntry;

typedef struct {
    char pad_00[0x64];
    BoundedEntry *entries;  /* 0x64 */
} WorldGrid;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 up;                /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x1C];
    GridHandle *handle;     /* 0x58 */
} Moby;

typedef struct {
    int field_00[8];
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];

extern Moby *func_L01_118C50(float *distance, VEC3 *pos);
extern void MOBY_SetActive__FP4Mobyb(Moby *object, int active);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *pos, float range, int mask, int flags);

static __inline__ void MulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void HideEntry(GridHandle *handle)
{
    if (handle->cell != 0xFFFF) {
        BoundedEntry *entries = G_dynaGrid[handle->grid].entries;

        if (entries != 0) {
            BoundedEntry *entry = &entries[handle->cell];

            entry->flags |= 8;
        }
    }
}

static __inline__ void ShowEntry(GridHandle *handle)
{
    if (handle->cell != 0xFFFF) {
        BoundedEntry *entries = G_dynaGrid[handle->grid].entries;

        if (entries != 0) {
            BoundedEntry *entry = &entries[handle->cell];

            entry->flags &= ~8;
        }
    }
}

static __inline__ void RemoveEntry(WorldGrid *grid, GridHandle *handle)
{
    if (handle->cell != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, handle->cell);
        handle->cell = 0xFFFF;
    }
}

Moby *func_L01_118E70(float *drop, Moby *self)
{
    VEC3 pos;
    CollSurfaceInfo info;
    float distance;
    float worldDistance;
    GridHandle *handle;
    Moby *below;

    handle = self->handle;
    MulAdd(&pos, &self->pos, &self->up, 0.5f);
    distance = 30.0f;
    HideEntry(handle);
    below = func_L01_118C50(&distance, &pos);
    ShowEntry(handle);

    if (below != 0 && distance < 0.01f) {
        MOBY_SetActive__FP4Mobyb(self, 0);
        RemoveEntry(&G_dynaGrid[handle->grid], handle);
        *drop = 0.0f;
        return 0;
    }
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&worldDistance, &info, &pos, distance, 0x4868, 0x4000)) {
        below = 0;
        distance = worldDistance;
    }
    if (distance < 30.0f) {
        *drop = pos.y - self->pos.y - distance;
        return below;
    }
    *drop = 0.0f;
    return 0;
}
