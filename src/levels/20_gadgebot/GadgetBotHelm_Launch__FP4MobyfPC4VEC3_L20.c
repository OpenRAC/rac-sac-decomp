/* GadgetBotHelm_Launch__FP4MobyfPC4VEC3 -- 888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a helm off its gadgebot along the given direction, or along its own up
 * axis, with a random spin, and puts it into the dynamic world grid.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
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
    char pad_46[0x12];
    struct HelmState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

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

typedef struct BALLPHYSICS_Body {
    char pad_00[0x38];
} BALLPHYSICS_Body;

typedef struct HelmState {
    WorldGridTransientLink link;    /* 0x00 */
    BALLPHYSICS_Body body;          /* 0x18 */
    const Moby *owner;              /* 0x50, the bot it returns to */
    VEC3 startPos;                  /* 0x54 */
    VEC3 startUp;                   /* 0x60 */
    VEC3 endPos;                    /* 0x6C */
    VEC3 endUp;                     /* 0x78 */
} HelmState;

extern const VEC3 g_zeroVec3;
extern char D_L20_0033ABB8[];
extern char D_L20_00206A08[];
extern WorldGrid G_dynaGrid[];
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, void *dispatcher, const void *config, const VEC3 *velocity,
    const VEC3 *spinAxis, float spinSin, float spinCos);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

/* A random direction, every one as likely. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, radius;

    out->z = rand() * 9.313226e-10f - 1.0f;
    angle = rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

/* The sine and cosine of an angle; the sine takes the angle's sign. */
static __inline__ void SinCos(float angle, float *s, float *c)
{
    *s = angle < 0.0f ? -1.0f : 1.0f;
    *c = cosf(angle);
    *s *= sqrtf(1.0f - *c * *c);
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

static __inline__ void AddTransient(WorldGridTransientLink *link, const Moby *moby)
{
    VEC3 min;
    VEC3 max;
    const MobyForm *form;
    unsigned int base;
    unsigned int attributes;

    link->kind = 2;
    link->owner = moby;
    link->previous = 0;
    link->next = 0;

    form = &moby->type->forms[moby->form];
    base = moby->flags & 0x1420;
    attributes = base | 1;
    if (form->solidMesh != 0)
        attributes = base | 0x81;
    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if ((moby->flags >> 3) & 1)
        attributes |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, moby))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

void GadgetBotHelm_Launch__FP4MobyfPC4VEC3(Moby *self, float speed, const VEC3 *direction)
{
    HelmState *state = self->state;
    VEC3 velocity;
    VEC3 spinAxis;
    float spinSin;
    float spinCos;

    state->owner = 0;
    Copy(&state->startPos, &g_zeroVec3);
    Copy(&state->endPos, &g_zeroVec3);
    Copy(&state->endUp, &g_zeroVec3);
    if (direction != 0)
        Set(&velocity, speed * direction->x, speed * direction->y, speed * direction->z);
    else
        Scale(&velocity, speed, &self->matrix.up);

    RandomDirection(&spinAxis);
    SinCos(0.3f, &spinSin, &spinCos);
    BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
        &state->body, D_L20_0033ABB8, D_L20_00206A08, &velocity, &spinAxis,
        spinSin, spinCos);
    self->color = 0;
    AddTransient(&state->link, self);
    self->mode = 0;
}
