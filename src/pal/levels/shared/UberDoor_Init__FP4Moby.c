/* UberDoor_Init__FP4Moby -- 752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a large door: looks up the entry of its model, loads its three
 * sounds, prepares its speed and trigger radius, joins the enemy wave that
 * unlocks it, colours it by its lock and enters it in the dynamic world grid.
 * The pointers that the three sound lookups return are not used.
 * Adapted from rac-sac-decomp src/levels/19_foundry/Lvl07Pipe_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    int mesh;                       /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    int id;                         /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct DoorModel {
    int mesh;                       /* 0x00 */
    float travel;                   /* 0x04 */
} DoorModel;

typedef struct UberDoorState {
    WorldGridIntersectResult link;  /* 0x00 */
    const DoorModel *model;         /* 0x08 */
    VEC3 closedPos;                 /* 0x0C */
    SoundHandle playing;            /* 0x18 */
    SOUND_ASSET_HANDLE sounds[3];   /* 0x1C */
    unsigned char locked;           /* 0x34 */
    unsigned char toggled;          /* 0x35 */
} UberDoorState;

typedef struct UberDoorParams {
    char pad_00[4];
    float speed;                    /* 0x04 */
    char pad_08[4];
    float radius;                   /* 0x0C */
    char pad_10[8];
    Moby *wave;                     /* 0x18 */
    char pad_1C[0x17];
    unsigned char showsLock;        /* 0x33 */
    char pad_34[8];
    unsigned int openBank;          /* 0x3C */
    unsigned int openSound;         /* 0x40 */
    unsigned int closeBank;         /* 0x44 */
    unsigned int closeSound;        /* 0x48 */
    unsigned int stopBank;          /* 0x4C */
    unsigned int stopSound;         /* 0x50 */
} UberDoorParams;

extern const DoorModel D_L01_002AE598[15];
extern SoundHandle G_invalidSoundHandle;

extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                                   unsigned int id);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *moby));

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ void CopyPoint(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const DoorModel *GetModel(unsigned int index)
{
    return &D_L01_002AE598[index];
}

int UberDoor_Init__FP4Moby(Moby *self)
{
    UberDoorState *state = self->state;
    UberDoorParams *params = self->params;
    int mesh;
    unsigned int i;

    state->model = 0;
    mesh = self->type->forms[self->form].mesh;
    for (i = 0; i < 15; i++) {
        if (GetModel(i)->mesh == mesh) {
            state->model = GetModel(i);
            break;
        }
    }
    if (state->model == 0)
        return 0;
    LoadSound(&state->sounds[0], params->openBank, params->openSound);
    LoadSound(&state->sounds[1], params->closeBank, params->closeSound);
    LoadSound(&state->sounds[2], params->stopBank, params->stopSound);
    params->speed = 1.0f / (params->speed * 25.0f);
    params->radius *= params->radius;
    CopyPoint(&state->closedPos, &self->pos);
    state->locked = 0;
    state->toggled = 0;
    state->playing = G_invalidSoundHandle;
    if (params->wave != 0 && params->wave->type->id == 0x1338F3CE) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave, self, 0);
        self->flags &= ~0x10;
        self->flags &= ~0x20;
    }
    if (params->showsLock)
        self->color = self->mode == 1 ? 0xFF3310DF : 0xFF33DF10;
    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x10);
    return 1;
}
