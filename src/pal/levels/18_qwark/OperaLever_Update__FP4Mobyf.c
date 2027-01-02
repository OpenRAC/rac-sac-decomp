/* OperaLever_Update__FP4Mobyf -- 712 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the lever and its sandbag rope only during their own verse, and after a
 * pull drops a new sandbag and swings the lever back.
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
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct ApeObj ApeObj;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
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

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct LeverParams {
    Moby *rope;                     /* 0x00 */
    int verse;                      /* 0x04 */
} LeverParams;

typedef struct LeverState {
    WorldGridIntersectResult link;  /* 0x00 */
} LeverState;

extern int OperaController_GetCurrentVerse__Fv(void);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                              float start);
extern void OperaSandbag_Spawn__FP4VEC3(VEC3 *pos);

/* Takes the entry out of the grid it is in. */
static __inline__ void RemoveLink(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void UpdateVisible(Moby *moby)
{
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, (moby->flags & 0x20) == 0, 0);
}

void OperaLever_Update__FP4Mobyf(Moby *self, float dt)
{
    LeverParams *params = self->params;
    LeverState *state = self->state;
    Moby *rope = params->rope;

    if (self->phase != 0) {
        if (OperaController_GetCurrentVerse__Fv() != params->verse) {
            self->flags |= 0x20;
            rope->flags |= 0x20;
            RemoveLink(&G_dynaGrid[state->link.grid], &state->link);
            self->phase = 0;
        }
    } else if (OperaController_GetCurrentVerse__Fv() == params->verse) {
        self->flags &= ~0x20;
        rope->flags &= ~0x20;
        AddLink(&state->link, GetCollisionAttributes(self) | 0x1010);
        self->phase = 1;
    }

    UpdateVisible(self);
    UpdateVisible(rope);

    if (self->mode == 2) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            self->mode = 0;
        }
    } else if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.5f) {
            OperaSandbag_Spawn__FP4VEC3(&params->rope->pos);
            self->mode = 2;
            self->timer = 0.0f;
        }
    }
}
