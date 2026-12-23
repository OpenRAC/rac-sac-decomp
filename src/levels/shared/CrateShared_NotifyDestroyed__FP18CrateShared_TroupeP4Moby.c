/* CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a destroyed crate out of its form's draw list, disables its grid entry and
 * links it into the troupe's list of destroyed crates.
 */

struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00, 0xFFFF when it is in no grid */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    struct Moby *owner;             /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGridBoundedEntry {
    char pad_00[8];
    unsigned short attributes;      /* 0x08 */
    char pad_0A[6];
} WorldGridBoundedEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    WorldGridBoundedEntry *entries; /* 0x64 */
} WorldGrid;

/* One drawn crate of a form. */
typedef struct LWInstance {
    unsigned char color[3];         /* 0x00 */
    unsigned char mobyIndex;        /* 0x03 */
    int unk_04[3];
} LWInstance;

typedef struct LWMODEL_File {
    char pad_00[0x14];
    LWInstance *instances;          /* 0x14 */
    int numDrawn;                   /* 0x18 */
    int numInstances;               /* 0x1C */
} LWMODEL_File;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
    char pad_45[7];
    LWInstance *instance;           /* 0x4C */
    char pad_50[8];
    WorldGridIntersectResult *entry; /* 0x58 */
    char pad_5C[0x10];
    struct Moby *nextDestroyed;     /* 0x6C */
    char pad_70[8];
    unsigned char bits;             /* 0x78 */
    char pad_79[3];
    void *object;                   /* 0x7C */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
} MobyType;

typedef struct CrateShared_Troupe {
    int unk_00;
    MobyType *type;                 /* 0x04 */
    LWMODEL_File *files;            /* 0x08 */
    char pad_0C[0x34];
    Moby *destroyed;                /* 0x40 */
} CrateShared_Troupe;

extern WorldGrid G_dynaGrid[];

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void func_L01_11AFC8(Moby *moby);

static __inline__ void RemoveEntry(WorldGrid *grid, WorldGridIntersectResult *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ WorldGridBoundedEntry *GetBoundedEntry(WorldGridBoundedEntry *entries, int i)
{
    return &entries[i];
}

static __inline__ LWMODEL_File *GetFile(CrateShared_Troupe *troupe, int form)
{
    return &troupe->files[form];
}

static __inline__ void DisableEntry(WorldGridIntersectResult *entry)
{
    if (entry->index != 0xFFFF) {
        WorldGridBoundedEntry *entries = G_dynaGrid[entry->grid].entries;

        if (entries != 0) {
            GetBoundedEntry(entries, entry->index)->attributes |= 0x28;
        }
    }
}

/* Moves the last drawn instance into the freed place. */
static __inline__ void RemoveInstance(LWMODEL_File *file, LWInstance *instance, Moby *mobys)
{
    LWInstance *last = &file->instances[--file->numDrawn];

    if (instance != last) {
        Moby *owner = &mobys[last->mobyIndex];

        *instance = *last;
        owner->instance = instance;
    }
}

void CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(CrateShared_Troupe *self, Moby *moby)
{
    if (moby->instance == 0) {
        if (!(moby->bits & 8)) {
            WorldGridIntersectResult *entry = moby->entry;

            RemoveEntry(&G_dynaGrid[entry->grid], entry);
        }
        return;
    }

    RemoveInstance(GetFile(self, moby->form), moby->instance, self->type->mobys);
    if (moby->bits & 2) {
        func_L01_11AFC8(moby);
        moby->bits &= ~6;
    }
    moby->instance = 0;
    DisableEntry(moby->entry);
    moby->bits |= 8;
    moby->nextDestroyed = self->destroyed;
    self->destroyed = moby;
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
    }
}
