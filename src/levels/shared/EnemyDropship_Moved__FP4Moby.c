/* EnemyDropship_Moved__FP4Moby -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the dropship again into the dynamic world grid after a move, does the
 * same for its second collision body at the vehicle section's position, and
 * shifts the five attached points by the distance the ship has moved.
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
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char kind;                     /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                     /* 0x0F */
    const struct Moby *owner;               /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    VEC3 pos;                               /* 0x00 */
    char pad_0C[0x38];
} DropshipPoint;

typedef struct {
    WorldGridTransientLink link;            /* 0x000 */
    WorldGridTransientLink sectionLink;     /* 0x018 */
    DropshipPoint points[5];                /* 0x030 */
    char pad_184[4];
    VEC3 lastPos;                           /* 0x188 */
} EnemyDropshipState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    EnemyDropshipState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max,
    unsigned int attributes);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(
    VEC4 *out, const VEC3 *pos, int *section, Moby **vehicle);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC4 *min, VEC4 *max,
    unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
        &G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC4 *min, VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Relink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

static __inline__ void CopyVec(VEC4 *dst, const VEC3 *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void SetPos(VEC3 *dst, const VEC4 *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC4 *delta)
{
    v->x += delta->x;
    v->y += delta->y;
    v->z += delta->z;
}

void EnemyDropship_Moved__FP4Moby(Moby *self)
{
    EnemyDropshipState *state = self->state;
    MobyForm *form = &self->type->forms[self->form];
    unsigned int base = self->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int attributes = base | 0x81;
    unsigned int gridAttributes;
    unsigned int i;

    if (form->unk_0C == 0) {
        attributes = alt;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->kind == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    gridAttributes = attributes | 0x10;
    Relink(&state->link, gridAttributes);
    {
        VEC4 sectionPos;
        VEC4 offset;

        if (VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&sectionPos, &self->pos, 0, 0)) {
            CopyVec(&offset, &self->pos);
            SetPos(&self->pos, &sectionPos);
            Relink(&state->sectionLink, gridAttributes);
            SetPos(&self->pos, &offset);
        } else {
            Unlink(&state->sectionLink);
        }
        Subtract(&offset, &self->pos, &state->lastPos);
        for (i = 0; i < 5; i++) {
            AddTo(&state->points[i].pos, &offset);
        }
    }
}
