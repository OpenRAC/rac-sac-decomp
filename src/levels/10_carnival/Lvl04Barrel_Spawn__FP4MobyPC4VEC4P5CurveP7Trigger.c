/* Lvl04Barrel_Spawn__FP4MobyPC4VEC4P5CurveP7Trigger -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a barrel at a position with the holder's orientation, gives it the
 * curve and trigger, one of its two looks and a random roll, and enters it in
 * the collision grid.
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

typedef struct Curve Curve;
typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[8];
    unsigned short flags;                       /* 0x0C */
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct BarrelState {
    WorldGridTransientLink link;    /* 0x00 */
    const Curve *curve;             /* 0x18 */
    Trigger *trigger;               /* 0x1C */
    MATRIX4 matrix;                 /* 0x20, without the roll */
    char pad_60[0xC];
    VEC3 lookAt;                    /* 0x6C */
    float turnSpeed;                /* 0x78 */
    float turnAngle;                /* 0x7C */
    float speed;                    /* 0x80 */
    float distance;                 /* 0x84 */
    unsigned char point;            /* 0x88 */
    int sound;                      /* 0x8C */
} BarrelState;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BarrelState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern const VEC3 G_UpVector;
extern WorldGrid G_dynaGrid[];
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int form, const MATRIX4 *matrix, int mode);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Lvl04Barrel_Roll__FP4Moby(Moby *self);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void SetMatrix(MATRIX4 *m, float fx, float fy, float fz, float rx, float ry, float rz,
                                 float ux, float uy, float uz, float px, float py, float pz)
{
    m->forward.x = fx;
    m->forward.y = fy;
    m->forward.z = fz;
    m->right.x = rx;
    m->right.y = ry;
    m->right.z = rz;
    m->up.x = ux;
    m->up.y = uy;
    m->up.z = uz;
    m->pos.x = px;
    m->pos.y = py;
    m->pos.z = pz;
    SetAffine(m);
}

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

/* The barrel hides from collision while it looks for the floor under it. */
static __inline__ void ClampToFloor(Moby *moby, WorldGridTransientLink *link)
{
    link->flags |= 8;
    GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.pos, 3.0f, 0, 1);
    link->flags &= ~8;
}

/* A random number that starts at a base and covers a range above it. */
static __inline__ float RandomFrom(float range, float base)
{
    return rand() * 4.65661287e-10f * range + base;
}

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
}

/* Boxes wider than eight units go to the coarse grid. */
static __inline__ int PickGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Insert(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                              unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

/* Collision attributes of the moby and its current form. */
static __inline__ unsigned int GetAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = (moby->flags & 0x1420) | 1;
    unsigned int attributes = form->unk_0C != 0 ? base | 0x80 : base;
    int solid;

    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    solid = (moby->flags >> 3) & 1;
    if (solid != 0) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        Insert(link, &min, &max, attributes, PickGrid(&min, &max));
    }
}

Moby *Lvl04Barrel_Spawn__FP4MobyPC4VEC4P5CurveP7Trigger(Moby *holder, const VEC4 *position, Curve *curve, Trigger *trigger)
{
    MATRIX4 matrix;
    Moby *barrel;

    SetMatrix(&matrix, holder->matrix.forward.x, holder->matrix.forward.y, holder->matrix.forward.z,
        holder->matrix.right.x, holder->matrix.right.y, holder->matrix.right.z,
        holder->matrix.up.x, holder->matrix.up.y, holder->matrix.up.z,
        position->x, position->y, position->z);
    barrel = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x39C3BF76, 0x39C3BF76, &matrix, 0);
    if (barrel != 0) {
        BarrelState *state = barrel->state;
        int look;

        state->curve = curve;
        state->trigger = trigger;
        state->speed = 0.0f;
        state->point = 0;
        Copy3(&state->lookAt, &barrel->matrix.pos);
        state->turnSpeed = 0.0f;
        state->turnAngle = 0.0f;
        look = rand() & 1;
        MOBY_SetGroupVisibilityMask__FPUsUcb(&barrel->drawFlags, 1, look);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&barrel->drawFlags, 2, !look);
        ClampToFloor(barrel, &state->link);
        AddScaled(&barrel->matrix.pos, &G_UpVector, 0.88f);
        CopyMatrix(&state->matrix, &barrel->matrix);
        state->distance = RandomFrom(6.28318548f, -3.14159274f);
        Lvl04Barrel_Roll__FP4Moby(barrel);
        InitLink(&state->link, barrel);
        AddToGrid(&state->link, GetAttributes(barrel));
    }
    return barrel;
}
