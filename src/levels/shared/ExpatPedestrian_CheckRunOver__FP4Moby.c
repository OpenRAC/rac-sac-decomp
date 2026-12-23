/* ExpatPedestrian_CheckRunOver__FP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the pedestrian when a vehicle touches it; its own entry in the world grid
 * is switched off during the search. Returns 1 when it was run over.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 VEC4;

typedef struct GridEntry {
    char pad_00[8];
    unsigned short flags;                   /* 0x08 */
    char pad_0A[6];
} GridEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    GridEntry *entries;                     /* 0x64 */
} WorldGrid;

typedef struct GridHandle {
    unsigned short index;                   /* 0x00 */
    char pad_02;
    unsigned char grid;                     /* 0x03 */
} GridHandle;

typedef struct PedestrianData {
    char pad_00[8];
    GridHandle handle;                      /* 0x08 */
} PedestrianData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    PedestrianData *state;                  /* 0x58 */
} Moby;

enum { GRID_ENTRY_IGNORED = 8 };

extern WorldGrid G_dynaGrid[];
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *pos, float radius,
    int a, int b, int c, int category, unsigned int flags);
extern int ExpatPedestrian_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby,
    float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact, Moby *source);

static __inline__ GridEntry *EntryAt(GridEntry *entries, unsigned int index)
{
    return &entries[index];
}

static __inline__ GridEntry *Entries(const GridHandle *handle)
{
    return G_dynaGrid[handle->grid].entries;
}

static __inline__ void IgnoreEntry(GridHandle *handle)
{
    if (handle->index != 0xFFFF) {
        GridEntry *entries = Entries(handle);

        if (entries != 0) {
            EntryAt(entries, handle->index)->flags |= GRID_ENTRY_IGNORED;
        }
    }
}

static __inline__ void RestoreEntry(GridHandle *handle)
{
    if (handle->index != 0xFFFF) {
        GridEntry *entries = Entries(handle);

        if (entries != 0) {
            EntryAt(entries, handle->index)->flags &= ~GRID_ENTRY_IGNORED;
        }
    }
}

int ExpatPedestrian_CheckRunOver__FP4Moby(Moby *moby)
{
    PedestrianData *data = moby->state;

    IgnoreEntry(&data->handle);
    if (MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&moby->pos, 0.25f, 0x29, 1, 0x8002,
            1, 0)) {
        ExpatPedestrian_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(moby, 0.0f, 2, 3, 0, 0, moby);
        return 1;
    }
    RestoreEntry(&data->handle);
    return 0;
}
