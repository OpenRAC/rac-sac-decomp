/* Lvl07VaultDoor_Init__FP4Moby -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a vault door: remembers its closed matrix and slide direction,
 * clears its motion and adds its collision box to the near or far dynamic grid.
 *
 * Adapted from rac-sac-decomp src/levels/19_foundry/Lvl07Piston_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];
    VEC4 pos;
} MATRIX4;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;         /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                          /* 0x0E */
    unsigned char grid;                          /* 0x0F */
    Moby *owner;                                 /* 0x10 */
    struct WorldGridTransientLink **previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    WorldGridTransientLink link;     /* 0x00 */
    MATRIX4 closedMatrix;            /* 0x18 */
    VEC3 slideDir;                   /* 0x58 */
    float distance;                  /* 0x64 */
    float speed;                     /* 0x68 */
    float handleAngle;               /* 0x6C */
    int sound;                       /* 0x70 */
} VaultDoorState;

typedef struct {
    char pad_00[0xC];
    int solidMesh;                   /* 0x0C */
    int blocksPlayer;                /* 0x10 */
    int blocksCamera;                /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                 /* 0x04 */
    char pad_08[0x43];
    unsigned char category;          /* 0x4B */
} MobyType;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    MATRIX4 matrix;                  /* 0x00 */
    MobyType *type;                  /* 0x40 */
    unsigned char form;              /* 0x44 */
    char pad_45[0x13];
    VaultDoorState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;              /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;      /* 0x76 */
    unsigned char updateDistance;    /* 0x77 */
};

extern WorldGrid G_dynaGrid[];
typedef struct {
    int value;
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                 unsigned int attributes, int index)
{
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[index], link, min, max, attributes);
}

int Lvl07VaultDoor_Init__FP4Moby(Moby *self)
{
    VaultDoorState *s = self->state;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    CopyVec3(&s->slideDir, (const VEC3 *)&self->matrix.row[0]);
    s->speed = 0.0f;
    s->handleAngle = 0.0f;
    s->distance = 0.0f;
    s->sound = G_invalidSoundHandle.value;
    self->updateDistance = 50;
    self->drawDistance = 50;
    CopyMatrix(&s->closedMatrix, &self->matrix);
    s->link.kind = 2;
    s->link.owner = self;
    s->link.previous = 0;
    s->link.next = 0;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->solidMesh != 0) {
        attributes |= 0x80;
    }
    if (form->blocksPlayer != 0) {
        attributes |= 0x100;
    }
    if (form->blocksCamera != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(&s->link, &min, &max, attributes, IsLarge(&min, &max));
    }
    return 1;
}
