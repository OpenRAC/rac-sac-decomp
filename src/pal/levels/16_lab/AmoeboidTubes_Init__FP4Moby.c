/* AmoeboidTubes_Init__FP4Moby -- 716 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Initialises an amoeboid tube: creates its amoeboid at a random height inside the tube,
 * picks a random rate for it and adds the tube to the dynamic grid.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Level06Computer_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[8];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridIntersectResult {
    unsigned short unk_00;                  /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    Moby *owner;                            /* 0x04 */
} WorldGridIntersectResult;

typedef struct AmoeboidTubesParams {
    char pad_00[0x40];
    unsigned char unk_40;                   /* 0x40 */
} AmoeboidTubesParams;

typedef struct AmoeboidTubesState {
    WorldGridIntersectResult link;          /* 0x00 */
    Moby *amoeboid;                         /* 0x08 */
    char pad_0C[4];
    float rate;                             /* 0x10 */
} AmoeboidTubesState;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char unk_47;                   /* 0x47 */
    char pad_48[0xC];
    AmoeboidTubesParams *params;            /* 0x54 */
    AmoeboidTubesState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern int rand(void);
extern WorldGrid G_dynaGrid[];
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix,
    unsigned char active);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid,
    WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.65661287e-10f);
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes, int index)
{
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max,
        attributes);
}

/* Boxes wider than 8 units go to the second grid. */
static __inline__ int GetGridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

int AmoeboidTubes_Init__FP4Moby(Moby *self)
{
    MATRIX4 matrix;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    float height;
    Moby *amoeboid;
    AmoeboidTubesParams *params = self->params;
    AmoeboidTubesState *state = self->state;

    CopyMatrix(&matrix, &self->matrix);
    if (self->type->forms[self->form].id == 0xBD40D23F) {
        height = RandomRange(matrix.row[3].y - 0.5f, matrix.row[3].y + 4.0f);
    } else {
        height = RandomRange(matrix.row[3].y - 0.5f, matrix.row[3].y + 8.0f);
    }
    matrix.row[3].y = height;
    state->rate = rand() * 4.65661287e-10f * (1.0f / 25.0f) + 1.0f / 25.0f;
    amoeboid = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC781DDFD, 0xC781DDFD, &matrix, 1);
    state->amoeboid = amoeboid;
    if (params->unk_40 != 0) {
        amoeboid->unk_47 = 1;
    }
    self->updateDistance = 60;
    self->drawDistance = 60;
    state->link.kind = 2;
    state->link.unk_00 = 0xFFFF;
    state->link.owner = self;
    attributes = GetGridAttributes(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, self)) {
        AddToGrid(&state->link, (VEC3 *)&min, (VEC3 *)&max, attributes,
            GetGridIndex((VEC3 *)&min, (VEC3 *)&max));
    }
    return 1;
}
