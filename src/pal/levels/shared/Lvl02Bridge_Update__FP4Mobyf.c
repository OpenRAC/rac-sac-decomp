/* Lvl02Bridge_Update__FP4Mobyf -- 968 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the level 2 bridge: once its gadget-bot widget is active, the
 * bridge fades in, flickers for two seconds, turns solid and joins the world grid.
 *
 * The retail code itself sets phase to 1 again after each flicker, although it
 * already is 1.
 *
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
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct BridgeParams {
    void *widget;                   /* 0x00 */
} BridgeParams;

typedef struct BridgeState BridgeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    BridgeParams *params;           /* 0x54 */
    BridgeState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int baseColor;         /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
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

struct BridgeState {
    WorldGridIntersectResult link;  /* 0x00 */
    float blend;                    /* 0x08 */
    float blendRate;                /* 0x0C */
    unsigned int fromColor;         /* 0x10 */
    unsigned int toColor;           /* 0x14 */
    int sound;                      /* 0x18 */
};

extern WorldGrid G_dynaGrid[];

extern int rand(void);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(void *widget);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const void *pos, float f0, float f1,
                                                         int flag, float f2, float f3, float f4);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;
    return low + range * (rand() * (1.0f / 2147483648.0f));
}

void Lvl02Bridge_Update__FP4Mobyf(Moby *self, float dt)
{
    BridgeParams *params = self->params;
    BridgeState *state = self->state;

    if (self->mode == 0) {
        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->widget)) {
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x6DBE0EA3, 0xC1CBD416, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->mode = 1;
            self->phase = 0;
            self->timer = 0.0f;
        }
    } else if (self->mode == 1) {
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer > 1.0f)
                self->timer = 1.0f;
            self->color = MU_LerpColor__FUiUif(0, 0x33AAAAAA, self->timer);
            if (self->timer >= 1.0f) {
                self->timer = 0.0f;
                state->blend = 0.0f;
                state->blendRate = 1.0f;
                state->fromColor = state->toColor = self->baseColor;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            state->blend += state->blendRate;
            if (state->blend > 1.0f)
                state->blend = 1.0f;
            self->color = MU_LerpColor__FUiUif(state->fromColor, state->toColor, state->blend);
            if (state->blend >= 1.0f) {
                float duration;

                state->blend = 0.0f;
                duration = RandomRange(1.0f / 25.0f, 0.2f);
                state->blendRate = 1.0f / (duration * 25.0f);
                state->fromColor = self->baseColor;
                state->toColor = MU_LerpColor__FUiUif(0x33333333, 0xFFFFFFFF,
                                                      RandomRange(0.0f, 1.0f));
                self->phase = 1;
            }
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 2.0f) {
                self->timer = 0.0f;
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            self->timer += 1.0f / 25.0f;
            if (self->timer > 1.0f)
                self->timer = 1.0f;
            self->color = MU_LerpColor__FUiUif(0, 0xFFFFFFFF, self->timer);
            if (self->timer >= 1.0f) {
                self->mode = 2;
                self->flags |= 0x10;
                AddStatic(&state->link, GetCollisionAttributes(self));
            }
        }
    }
}
