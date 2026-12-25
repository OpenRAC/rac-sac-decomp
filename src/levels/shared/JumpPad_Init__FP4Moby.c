/* JumpPad_Init__FP4Moby -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a jump pad up: ties it to its enemy wave, enters it in the dynamic
 * world grid, and gives it the colour of its mode.
 * The result of the second link call is not looked at, and the test for mode 0 can
 * never succeed, because the mode has just been made 1 or 2.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;              /* 0x0C */
    int blocksPlayer;           /* 0x10 */
    int blocksCamera;           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x28];
    unsigned int id;            /* 0x30 */
    char pad_34[0x17];
    unsigned char category;     /* 0x4B */
} MobyType;

struct Moby;
struct MobyLink;

/* A reference to another object, found by its number when the level starts. */
typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
    int id;                     /* 0x04 */
} MobyLink;

typedef struct JumpPadParams {
    MobyLink target;            /* 0x00 */
    MobyLink wave;              /* 0x08 */
} JumpPadParams;

/* An object's entry in the world grid, kept by index. */
typedef struct WorldGridIntersectResult {
    unsigned short index;       /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char grid;         /* 0x03 */
    const struct Moby *owner;   /* 0x04 */
} WorldGridIntersectResult;

typedef struct SOUND_HANDLE {
    int id;                     /* 0x00 */
} SOUND_HANDLE;

typedef struct JumpPadState {
    WorldGridIntersectResult link;  /* 0x00 */
    int field_08;               /* 0x08 */
    SOUND_HANDLE sound;         /* 0x0C */
} JumpPadState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    JumpPadParams *params;      /* 0x54 */
    JumpPadState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[4];
    unsigned int color;         /* 0x6C */
    char pad_70[7];
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern SOUND_HANDLE G_invalidSoundHandle;
extern unsigned int D_L04_0028A3B4;
extern unsigned int D_L04_0028A3B8;

extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void JumpPad_Activate__FP4Moby(Moby *moby);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*done)(Moby *));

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

static __inline__ void InsertBounded(WorldGridIntersectResult *link, const VEC3 *min,
                                     const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitBounded(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->index = 0xFFFF;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddBounded(WorldGridIntersectResult *link, const Moby *owner,
                                  unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, owner))
        InsertBounded(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int JumpPad_Init__FP4Moby(Moby *self)
{
    JumpPadParams *params = self->params;
    JumpPadState *state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0);
    if (params->wave.moby != 0 && params->wave.moby->type->id == 0x1338F3CE) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, JumpPad_Activate__FP4Moby);
        params->wave.moby = 0;
        if (self->mode != 0)
            self->flags &= ~0x20;
    }
    state = self->state;
    state->field_08 = 0;
    if (self->mode != 2)
        self->mode = 1;
    if (self->mode == 0) {
        self->flags |= 0x20;
    } else {
        InitBounded(&state->link, self);
        AddBounded(&state->link, self, GetCollisionAttributes(self));
    }
    if (self->mode == 2)
        self->color = D_L04_0028A3B8;
    else
        self->color = D_L04_0028A3B4;
    self->updateDistance = 64;
    state->sound = G_invalidSoundHandle;
    self->flags &= ~0x10u;
    return 1;
}
