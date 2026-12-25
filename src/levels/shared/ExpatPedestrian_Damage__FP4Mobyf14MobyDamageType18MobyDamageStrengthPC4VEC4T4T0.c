/* ExpatPedestrian_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the pedestrian at the first hit: sets flag 8 of its grid entry and
 * plays its death animation. A hit of type 2 also registers it with the vehicle section.
 */

typedef struct VEC4 VEC4;

typedef struct GridEntry {
    char pad_00[8];
    unsigned short flags;           /* 0x08 */
    char pad_0A[6];
} GridEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    GridEntry *entries;             /* 0x64 */
} WorldGrid;

typedef struct GridHandle {
    unsigned short index;           /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
} GridHandle;

typedef struct PedestrianState {
    char pad_00[8];
    GridHandle link;                /* 0x08 */
    char pad_0C[0x69];
    unsigned char lockHeight;       /* 0x75 */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x58];
    PedestrianState *state;         /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

enum { GRID_ENTRY_IGNORED = 8 };

extern WorldGrid G_dynaGrid[];

extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);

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

int ExpatPedestrian_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage,
    int type, int strength, const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    PedestrianState *state = self->state;

    if (self->flags & 8)
        return 1;
    if (type == 2) {
        state->lockHeight = 1;
        VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    }
    self->flags |= 8;
    IgnoreEntry(&state->link);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x16, 0.125f, 0, 1, 0.0f);
    return 3;
}
