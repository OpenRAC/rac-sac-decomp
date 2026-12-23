/* Lvl07PipeLid_Init__FP4Moby -- 800 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a pipe lid up. When its door is already open the lid lies shut and its pipe is
 * closed; otherwise it is turned open by a slightly random angle about its hinge. Either
 * way it is entered in the dynamic world grid.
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
    VEC4 row[4];                    /* 0x00 */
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
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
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

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct PipeLidParams {
    Moby *pipe;                     /* 0x00 */
    Moby *target;                   /* 0x04 */
} PipeLidParams;

typedef struct PipeLidState {
    WorldGridTransientLink link;    /* 0x00 */
    float speed;                    /* 0x18 */
    float acceleration;             /* 0x1C */
    float angle;                    /* 0x20 */
    MATRIX3 closedMatrix;           /* 0x24 */
} PipeLidState;

#define RADIANS(degrees) ((degrees) * 3.14159265f / 180.0f)

extern int rand(void);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z,
                                                       float angle);
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int door);
extern void Lvl07Pipe_Close__FP4Mobyb(Moby *pipe, int silent);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
}

int Lvl07PipeLid_Init__FP4Moby(Moby *self)
{
    PipeLidState *state = self->state;
    PipeLidParams *params = self->params;

    InitTransient(&state->link, self);
    self->updateDistance = 60;
    self->drawDistance = 60;
    state->speed = 0.0f;
    state->acceleration = RADIANS(0.1f);
    state->angle = RandomRange(RADIANS(95.0f), RADIANS(105.0f));
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&state->closedMatrix, &self->matrix);
    if (GLOBALVARS_IsDoorOpen__FUi(self->door)) {
        SetMode(self, 2);
        Lvl07Pipe_Close__FP4Mobyb(params->pipe, 1);
        if (params->target != 0)
            params->target->flags |= 0x10;
        AddTransient(&state->link, GetCollisionAttributes(self));
    } else {
        VEC3 position;

        SetMode(self, 0);
        CopyVec3(&position, (VEC3 *)&self->matrix.row[3]);
        VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(&self->matrix, self->matrix.row[0].x,
                                                   self->matrix.row[0].y, self->matrix.row[0].z,
                                                   state->angle);
        CopyVec3((VEC3 *)&self->matrix.row[3], &position);
        AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    }
    return 1;
}
