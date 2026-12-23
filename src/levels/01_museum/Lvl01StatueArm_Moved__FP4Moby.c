/* Lvl01StatueArm_Moved__FP4Moby -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a statue arm to the pose between two key rotations, carries the player standing
 * on it along and updates its entry in the world grid.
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
    char pad_18[8];
    unsigned int shrapnel;          /* 0x20 */
    char pad_24[0x10];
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
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
} Moby;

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

typedef struct StatueArmState {
    unsigned char unk_00;           /* 0x00 */
    char pad_01[3];
    WorldGridTransientLink link;    /* 0x04 */
    MATRIX4 matrix;                 /* 0x1C, where the arm was placed */
    float progress;                 /* 0x5C */
    int pose;                       /* 0x60 */
} StatueArmState;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x1EC];
    Moby *ground;                   /* 0x22C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern QUAT D_L01_003B0790[];
extern unsigned char D_L01_0026C4C4;

extern void Quat_Slerp__FP4QUATPC4QUATT1f(QUAT *out, const QUAT *a, const QUAT *b, float t);
extern void Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *m, const QUAT *q);
extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a,
                                                        const MATRIX4 *b);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);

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
    InsertTransient(link, min, max, attributes, grid);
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

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*value > *high)
        return high;
    return value;
}

static __inline__ float Saturate(const float *value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(value, &low, &high);
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ int IsStandingOn(PLAYER *player, const Moby *moby)
{
    return player->ground == moby && CLANK_IsOnGround__FP6PLAYER(player);
}

void Lvl01StatueArm_Moved__FP4Moby(Moby *self)
{
    StatueArmState *state = self->state;
    float t = Saturate(&state->progress);
    QUAT q;
    MATRIX4 rotation;

    SetIdentity(&q);
    Quat_Slerp__FP4QUATPC4QUATT1f(&q, &D_L01_003B0790[state->pose],
                                  &D_L01_003B0790[state->pose + 1], t);
    Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(&rotation, &q);
    if (self->mode != 0 && self->mode != 2) {
        PLAYER *player = g_pActivePlayer;

        if (IsStandingOn(player, self)) {
            MATRIX4 matrix;

            if (!VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&matrix, &self->matrix)) {
                if (!D_L01_0026C4C4)
                    D_L01_0026C4C4 = 1;
                return;
            }
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&matrix, &player->matrix, &matrix);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&matrix, &matrix, &rotation);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&matrix, &matrix, &state->matrix);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
        }
    }
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &rotation, &state->matrix);
    UpdateTransient(&state->link, GetCollisionAttributes(self));
}
