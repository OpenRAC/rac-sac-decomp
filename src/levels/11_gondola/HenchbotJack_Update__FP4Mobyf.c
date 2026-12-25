/* HenchbotJack_Update__FP4Mobyf -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the henchbot's state machine with the scale taken out of its matrix,
 * then scales it up, except in the launch state before its last step, the drop.
 * After a move its entry in the world grid is renewed.
 * Attribute bit 0x400 can be set twice, from flag bit 3 and again from flag
 * 0x1000000, as the retail code does.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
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

typedef struct JackData JackData;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    JackData *data;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct LaunchData {
    int step;                       /* 0x00 */
} LaunchData;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    LaunchData *data;               /* 0x0C: data of the current state */
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct JackData {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[0x68];
    float scale;                    /* 0x88 */
    unsigned char moved;            /* 0x8C */
    char pad_8D[3];
    StateMachine machine;           /* 0x90 */
    char pad_A4[0x48];
    State launch;                   /* 0xEC */
};

extern WorldGrid G_dynaGrid[];
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

static __inline__ void ScaleMatrix(MATRIX4 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, m, scale, scale, scale);
}

/* Tells whether the henchbot is drawn enlarged in its current state. */
static __inline__ unsigned char IsEnlarged(Moby *moby, StateMachine *machine)
{
    if (machine->current == &moby->data->launch)
        return machine->current->machine->data->step == 2;
    return 1;
}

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

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void ReinsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                         const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

/* Same after a move: an owner without a collision box leaves the grid. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

void HenchbotJack_Update__FP4Mobyf(Moby *self, float dt)
{
    JackData *data = self->data;

    ScaleMatrix(&self->matrix, 1.0f / data->scale);
    Update__12StateMachinef(&data->machine, dt);
    if (IsEnlarged(self, &data->machine))
        data->scale = 2.8f;
    else
        data->scale = 1.0f;
    ScaleMatrix(&self->matrix, data->scale);
    if (data->moved && (self->flags & 1)) {
        unsigned int attributes = GetFormAttributes(self, (self->flags >> 3) & 1) | 0x10;

        if (self->flags & 0x1000000)
            attributes |= 0x400;
        UpdateTransient(&data->link, attributes);
    }
}
