/* BeeMine_LandHive__FP4Moby -- 1884 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lands the hive of a bee mine on a surface: turns it away from the surface,
 * throws up a few puffs and puts it back into the dynamic world grid.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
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
    struct BeeMineState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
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

/* Puts an owner that has a collision box into the grid. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct BeeMineState {
    char pad_00[4];
    WorldGridTransientLink link;    /* 0x04 */
    char pad_1C[0x20];
    VEC3 surfaceNormal;             /* 0x3C */
} BeeMineState;

extern const VEC3 G_UpVector;
extern int rand(void);
extern float sqrtf(float x);
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int system, const VEC3 *pos,
    const VEC3 *velocity, float size, float x1, float x2, float x3, float x4, float x5, unsigned int color, float x6,
    int blend, unsigned int texture, float x7, int flag1, int flag2, int x8);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + RandomUnit() * range;
}

static __inline__ void Negate(VEC4 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

/* Makes the other two axes of a matrix fit its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy3(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* A random point near another one. */
static __inline__ const VEC3 *Scatter(VEC3 *out, const Moby *moby, float min, float max)
{
    out->x = moby->matrix.pos.x + RandomRange(min, max);
    out->y = moby->matrix.pos.y + RandomRange(min, max);
    out->z = moby->matrix.pos.z + RandomRange(min, max);
    return out;
}

static __inline__ void SpawnPuff(const VEC3 *pos, const VEC4 *velocity, float size, float life, float fade, int blend)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(1, pos, (const VEC3 *)velocity, size, 0.0f,
        life, life - fade, 0.02f, 0.01f, 0x80808080, 0.98f, blend, 0x7D, 0.0f, 1, 0, 0);
}

/* Makes the other two axes of a matrix fit an axis given for the forward one. */
static __inline__ void Orient(MATRIX4 *m, const VEC4 *forward, const VEC4 *up)
{
    m->forward = *forward;
    Cross(&m->right, (const VEC3 *)up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

void BeeMine_LandHive__FP4Moby(Moby *self)
{
    BeeMineState *state = self->state;
    VEC4 forward;
    unsigned int i;

    Negate(&forward, &state->surfaceNormal);
    forward.y = 0.0f;
    forward.w = 0.0f;
    Normalize(&forward);
    BuildBasis(&self->matrix, &forward, &G_UpVector);

    for (i = 0; i < 4; i++) {
        VEC3 pos;
        const VEC3 *where;
        float size;
        float life;

        where = Scatter(&pos, self, -0.2f, 0.2f);
        size = RandomRange(0.75f, 1.0f);
        life = RandomRange(25.0f, 35.0f);
        {
            float rise = 0.06f;
            VEC4 velocity = {0.0f, rise, 0.0f, 0.0f};

            SpawnPuff(where, &velocity, size, life, 8.0f, i < 2 ? 3 : 1);
        }
    }

    AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    Normalize(&self->matrix.forward);
    Orient(&self->matrix, &self->matrix.forward, &self->matrix.up);
    self->mode = 3;
}
