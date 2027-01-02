/* DroneSpawner_Init__FP4Moby -- 628 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a drone spawner up: makes a spawn template from its content unless that is
 * a titanium bolt found already, works out the direction the drones leave in, and
 * enters the spawner in the dynamic world grid. The mesh it looks up for its tie is
 * not used here, as in the original.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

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
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct TieType {
    char pad_00[4];
    int mesh;                       /* 0x04 */
} TieType;

typedef struct Tie {
    MATRIX4 matrix;                 /* 0x00 */
    TieType *type;                  /* 0x40 */
} Tie;

/* An object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct TitaniumBoltParams {
    char pad_00[0x1C];
    unsigned char boltId;           /* 0x1C */
} TitaniumBoltParams;

typedef struct DroneSpawnerParams {
    char pad_00[0x5C];
    Moby *content;                  /* 0x5C */
    char pad_60[4];
    Tie *tie;                       /* 0x64 */
} DroneSpawnerParams;

typedef struct DroneSpawnerState {
    WorldGridIntersectResult link;  /* 0x00 */
    VEC3 direction;                 /* 0x08 */
    int unk_14;                     /* 0x14 */
    unsigned int contentTemplate;   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    int unk_20;                     /* 0x20 */
    int scrapCount;                 /* 0x24 */
} DroneSpawnerState;

extern unsigned int G_levelId;
extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern int GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(unsigned int level, unsigned int bolt);
extern unsigned int Spawner_CreateTemplate__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void *GDEMESH_GetMesh__Fi(int mesh);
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
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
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

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->index = 0xFFFF;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ int IsContentFound(const Moby *content)
{
    const TitaniumBoltParams *params = content->params;

    return GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(G_levelId, params->boltId);
}

static __inline__ void Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

int DroneSpawner_Init__FP4Moby(Moby *self)
{
    DroneSpawnerParams *params = self->params;
    DroneSpawnerState *state = self->state;

    self->drawDistance = 40;
    self->updateDistance = 40;
    if (params->content != 0) {
        if (IsContentFound(params->content))
            state->contentTemplate = 0xFFFFFFFF;
        else
            state->contentTemplate = Spawner_CreateTemplate__FP4Moby(params->content);
        MOBY_DestroyMoby__FP4MobybN21(params->content, 0, 0, 1);
    }
    Negate(&state->direction, &self->matrix.right);
    SetLength(&state->direction, 1.2f * (1.0f / 25.0f));
    state->unk_14 = 0;
    state->unk_20 = 0;
    state->scrapCount = 0;
    state->unk_1C = 0.0f;
    GDEMESH_GetMesh__Fi(params->tie->type->mesh);
    self->mode = 0;
    InitLink(&state->link, self);
    AddLink(&state->link, GetCollisionAttributes(self));
    return 1;
}
