/* RATCHET_SetMoby__FP7RATCHETP4Moby -- 1472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the Ratchet player to its moby: sets up the player on the ground, squares
 * up the moby's matrix, enters the moby into the dynamic world grid, installs the
 * joint callbacks and creates the wrench. Always returns 1.
 *
 * As in the retail code, the player's moby pointer is stored twice with the same
 * value, and the result of the ground check is not used.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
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

typedef struct Moby Moby;
typedef struct RATCHET RATCHET;

typedef struct ANIM_Mixer {
    char pad_00[0x10];
    int field_10;                   /* 0x10 */
    char pad_14[0x9C];
    void (*getJoints)(Moby *moby);  /* 0xB0 */
    void (*modifyJoints)(Moby *moby); /* 0xB4 */
    RATCHET *callbackOwner;         /* 0xB8 */
} ANIM_Mixer;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;             /* 0x64 */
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
    char pad_00[0x68];
} WorldGrid;

typedef struct EasedValue {
    float value;                    /* 0x00 */
    float target;                   /* 0x04 */
} EasedValue;

struct RATCHET {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0xB8];
    VEC4 direction;                 /* 0x0F8 */
    VEC4 targetDirection;           /* 0x108 */
    char pad_118[0xBC];
    EasedValue easedHeight;         /* 0x1D4 */
    char pad_1DC[0x84];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x150];
    Moby *wrench;                   /* 0x3B4 */
    Moby *moby_3B8;                 /* 0x3B8 */
    char pad_3BC[0x6D8];
    WorldGridTransientLink link;    /* 0xA94 */
};

typedef struct PLR_VTABLE PLR_VTABLE;
typedef struct PLR_FALL_STATUS PLR_FALL_STATUS;

extern RATCHET *g_pRatchetPlayer;
extern PLR_VTABLE D_L03_002D7EB8;
extern WorldGrid G_dynaGrid[];
extern const MATRIX4 g_identityMatrix;

extern float sqrtf(float x);
extern void PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(RATCHET *self, const PLR_VTABLE *vtable, Moby *moby);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    RATCHET *self, float *height, float above, float below, float *speed, PLR_FALL_STATUS *status, VEC3 *normal);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void RATCHET_GetHeroJoints__FP4Moby(Moby *moby);
extern void RATCHET_ModifyHeroJoints__FP4Moby(Moby *moby);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void RATCHET_SetHeroMoby__FP7RATCHETP4Moby(RATCHET *self, Moby *moby);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, RATCHET *owner);
extern void RATCHET_ShowPlayer__FP6PLAYERb(RATCHET *self, int show);
extern void PLAYER_ActivateIfContinePoint__FP6PLAYER(RATCHET *self);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Rebuilds the right and up rows around the forward row. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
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

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

/* Moves the entry into the grid that suits the owner's collision box. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        Unlink(link);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, int kind, const Moby *owner)
{
    link->kind = kind;
    link->owner = owner;
}

int RATCHET_SetMoby__FP7RATCHETP4Moby(RATCHET *self, Moby *moby)
{
    g_pRatchetPlayer = self;
    PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(self, &D_L03_002D7EB8, moby);
    self->moby = moby;
    Copy3(&self->matrix.pos, &moby->matrix.pos);
    PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
        self, &self->matrix.pos.y, 10.0f, 0.2f, 0, 0, 0);
    self->easedHeight.target = self->easedHeight.value = self->matrix.pos.y;

    Orthonormalize(&moby->matrix);
    self->moby = moby;
    self->matrix = moby->matrix;

    InitTransient(&self->link, 2, moby);
    UpdateTransient(&self->link, GetCollisionAttributes(self->moby) | 0x40);

    Copy4(&self->direction, &self->matrix.forward);
    Copy4(&self->targetDirection, &self->matrix.forward);

    moby->mixer->getJoints = RATCHET_GetHeroJoints__FP4Moby;
    moby->mixer->modifyJoints = RATCHET_ModifyHeroJoints__FP4Moby;
    moby->mixer->callbackOwner = self;

    self->wrench = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(
        SIG_CalcCaseInsensitiveSignature__FPCc("Wrench"),
        SIG_CalcCaseInsensitiveSignature__FPCc("WrenchDefault"), &g_identityMatrix, 0);
    if (self->wrench != 0) {
        self->wrench->mixer->field_10 = 0;
        self->wrench->flags |= 0x10;
        self->wrench->flags |= 0x20;
    }

    RATCHET_SetHeroMoby__FP7RATCHETP4Moby(self, moby);
    if (self->moby != 0)
        MOBY_SetOwner__FP4MobyP6PLAYER(self->moby, self);
    if (self->wrench != 0)
        MOBY_SetOwner__FP4MobyP6PLAYER(self->wrench, self);
    if (self->moby_3B8 != 0)
        MOBY_SetOwner__FP4MobyP6PLAYER(self->moby_3B8, self);
    RATCHET_ShowPlayer__FP6PLAYERb(self, 0);
    PLAYER_ActivateIfContinePoint__FP6PLAYER(self);
    return 1;
}
