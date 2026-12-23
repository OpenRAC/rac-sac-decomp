/* ClankVehicle_Moved__FP4Moby -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moved-callback of Clank's vehicle: carries the player along, updates the target
 * position and re-registers the vehicle's link in the near or far dynamic grid.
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
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0xC];
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[0x1C];
} Form;

typedef struct {
    char pad_00[4];
    Form *forms;                            /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B;                 /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct Link {
    struct Link *next;                      /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct Link **previous;                 /* 0x14 */
} Link;

typedef struct Vehicle {
    char pad_00[0xD4];
    Link link;                              /* 0xD4 */
} Vehicle;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    Vehicle *state;                         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x00 */
} PLAYER;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern PLAYER *g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern void GAMETARGET_SetTargetPos__FPC4VEC3(const VEC3 *p);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, Link *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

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
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void Insert(Link *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GridAttributes(Moby *m)
{
    Form *form = &m->type->forms[m->form];
    unsigned int base = m->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->field_0C != 0 ? 0x80 : 0);
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (m->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((m->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

void ClankVehicle_Moved__FP4Moby(Moby *self)
{
    Vehicle *vehicle = self->state;
    Link *link = &vehicle->link;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    attributes = GridAttributes(self) | 0x50;
    CopyMatrix(&g_pActivePlayer->matrix, &self->matrix);
    GAMETARGET_SetTargetPos__FPC4VEC3((VEC3 *)&self->matrix.row[3]);
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        Insert(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}
