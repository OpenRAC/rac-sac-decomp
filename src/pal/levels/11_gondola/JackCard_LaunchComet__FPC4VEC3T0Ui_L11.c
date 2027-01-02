/* JackCard_LaunchComet__FPC4VEC3T0Ui -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a comet card at a position, heading in the given direction with a random
 * spin and wobble, and enters it in the dynamic world grid.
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
    char pad_18[0x14];
    float scale;                    /* 0x2C */
    char pad_30[4];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct Sub {
    char pad_00[0x98];
    char blendInfo[0x18];           /* 0x98 */
    void (*postAnim)(Moby *self);   /* 0xB0 */
    void (*modifyJoints)(Moby *self);   /* 0xB4 */
} Sub;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct JackCardState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 center;                    /* 0x18 */
    VEC3 left;                      /* 0x24 */
    VEC3 up;                        /* 0x30 */
    float radius;                   /* 0x3C */
    float spinSpeed;                /* 0x40 */
    float angle;                    /* 0x44 */
    unsigned char reverse;          /* 0x48 */
} JackCardState;

extern const VEC3 G_UpVector;
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *matrix, int n);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *up, VEC3 *left, const VEC3 *forward,
                                                 const VEC3 *worldUp);
extern void JackCard_BlowUpdateMatrix__FP4Moby(Moby *self);

/* Random value between two bounds. */
static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * 4.6566129e-10f * range;
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void JackCard_LaunchComet__FPC4VEC3T0Ui(const VEC3 *position, const VEC3 *direction,
                                        unsigned int phase)
{
    Moby *card = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9829C460, 0x9829C460, 0, 0);
    JackCardState *state;

    if (card == 0)
        return;
    card->phase = phase;
    card->mode = 2;
    card->target = 0;
    state = card->state;
    CopyVector(&state->center, position);
    CopyVector((VEC3 *)&card->matrix.row[0], direction);
    card->matrix.row[0].w = 0.0f;
    card->matrix.row[1].w = 0.0f;
    card->matrix.row[2].w = 0.0f;
    card->matrix.row[3].w = 1.0f;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&state->up, &state->left,
                                         (const VEC3 *)&card->matrix.row[0], &G_UpVector);
    state->angle = RandomRange(-3.14159274f, 3.14159274f);
    state->radius = RandomRange(0.3f, 0.6f);
    state->spinSpeed = RandomRange(6.0f * 3.14159274f * (1.0f / 25.0f), 9.0f * 3.14159274f * (1.0f / 25.0f));
    state->reverse = rand() & 1;
    JackCard_BlowUpdateMatrix__FP4Moby(card);
    AddTransient(&state->link, GetCollisionAttributes(card));
}
