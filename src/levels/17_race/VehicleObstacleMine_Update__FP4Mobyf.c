/* VehicleObstacleMine_Update__FP4Mobyf -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a mine while its section can be hit and hides it otherwise, blows it up when
 * something sets it off and refreshes the attributes of its world grid entry.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float height;                   /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[7];
    void *object;                   /* 0x4C */
    char pad_50[8];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x13];
    unsigned char group;            /* 0x7B */
} Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00, 0xFFFF when it is in no grid */
    char pad_02;
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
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

typedef struct MineState {
    VEC3 targetPos;                 /* 0x00 */
    WorldGridIntersectResult entry; /* 0x0C */
} MineState;

extern WorldGrid G_dynaGrid[];
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void VehicleObstacleMineShared_ExplosionUpdate__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern int VehicleObstacleMineShared_Detonate__FP4MobyPC4VEC3b(Moby *self, const VEC3 *pos, int force);
extern void VehicleObstacleMine_BlowUp__FP4Moby(Moby *self);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (((unsigned int)moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

static __inline__ void SetEntryAttributes(WorldGridIntersectResult *entry, unsigned int attributes)
{
    if (entry->index != 0xFFFF) {
        WorldGridBoundedEntry *entries = G_dynaGrid[entry->grid].entries;

        if (entries != 0) {
            WorldGridBoundedEntry *bounded = entries + entry->index;

            bounded->attributes = attributes;
        }
    }
}

/* Shows or hides a moby together with its drawn object. */
static __inline__ void HideMoby(Moby *moby)
{
    moby->flags |= 0x20;
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
}

static __inline__ void ShowMoby(Moby *moby)
{
    moby->flags &= ~0x20;
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, 1, 0);
}

void VehicleObstacleMine_Update__FP4Mobyf(Moby *self, float dt)
{
    MineState *state = self->state;
    unsigned int attributes = GetFormAttributes(self);
    int collidable = VehicleSection_IsGroupCollidable__Fi(self->group);
    int hidden = self->flags & 8;

    if (hidden || !collidable) {
        attributes |= 8;
        if (hidden)
            VehicleObstacleMineShared_ExplosionUpdate__FP4MobyPC4VEC3(self, &state->targetPos);
        HideMoby(self);
    } else if (VehicleObstacleMineShared_Detonate__FP4MobyPC4VEC3b(self, &state->targetPos, 1)) {
        VehicleObstacleMine_BlowUp__FP4Moby(self);
        return;
    }
    if (collidable)
        ShowMoby(self);
    SetEntryAttributes(&state->entry, attributes);
}
