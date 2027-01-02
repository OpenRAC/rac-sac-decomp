/* JackCard_Launch__FPC4VEC3T0 -- 1672 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws a card from a position in the given direction: lays a curve with a random
 * swing past the player, points the card along it, gives it a random side and picture and
 * enters it in the dynamic world grid.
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

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    char pad_48[0xC];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[8];
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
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

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct Cubic3D {
    float coefficients[12];
} Cubic3D;

typedef struct CardState {
    WorldGridTransientLink link;    /* 0x00 */
    Cubic3D path;                   /* 0x18 */
    VEC3 velocity;                  /* 0x48 */
    float rate;                     /* 0x54 */
    VEC3 lastPos;                   /* 0x58 */
    unsigned char frame;            /* 0x64 */
} CardState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;

/* Frame of the period on which the next card tests its way. */
typedef struct FrameCounter {
    int next;                       /* 0x00 */
} FrameCounter;

extern FrameCounter D_L11_00284D7C;
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *matrix, int n);
extern void MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(Cubic3D *out, const VEC3 *start,
                                                      const VEC3 *startTangent, const VEC3 *end,
                                                      const VEC3 *endTangent);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077392578125e-10f;
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float t)
{
    out->x = t * v->x;
    out->y = t * v->y;
    out->z = t * v->z;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float t)
{
    float x = dir->x * t;
    float y = dir->y * t;
    float z = dir->z * t;

    out->x = from->x + x;
    out->y = from->y + y;
    out->z = from->z + z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Gives a vector the wanted length; one that is almost zero stays as it is.
 * scale holds the squared length first and the factor afterwards. */
static __inline__ void SetLength2(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ float FlatDistance(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Combine(VEC3 *out, const VEC3 *a, float s, const VEC3 *b, float t)
{
    float ax = s * a->x;
    float ay = s * a->y;
    float az = s * a->z;

    out->x = ax + b->x * t;
    out->y = ay + b->y * t;
    out->z = az + b->z * t;
}

/* Sine and cosine of an angle between -pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void JackCard_Launch__FPC4VEC3T0(const VEC3 *position, const VEC3 *direction)
{
    Moby *card = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9829C460, 0x9829C460, 0, 0);
    CardState *state;
    float distance;
    VEC3 end;
    VEC2 side;
    VEC2 circle;
    VEC3 swing;
    VEC3 startTangent;
    VEC3 endTangent;
    float angle;
    float amount;
    float sine;
    float cosine;

    if (card == 0)
        return;
    card->mode = 0;
    card->timer = 0.0f;
    state = card->state;
    distance = FlatDistance(position, &g_pActivePlayer.player->pos);
    state->rate = 24.0f * (1.0f / 50.0f) / distance;
    PointAlong(&end, position, direction, distance);
    side.x = -direction->z;
    side.y = direction->x;
    SetLength2(&side, 1.0f);
    angle = RandomUnit() * 2.0f * 3.14159274f;
    circle.x = cosf(angle);
    circle.y = sinf(angle);
    swing.x = circle.x * side.x;
    swing.y = circle.y;
    swing.z = circle.x * side.y;
    amount = RandomUnit();
    PointAlong(&end, &end, &swing, amount * 3.5f);
    Scale(&startTangent, direction, 4.5f);
    SinCos(amount * 1.04719758f, &sine, &cosine);
    Combine(&endTangent, &swing, sine * 4.5f, direction, cosine * 4.5f);
    Scale(&state->velocity, &endTangent, state->rate);
    MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(&state->path, position, &startTangent, &end, &endTangent);
    CopyVector((VEC3 *)&card->matrix.row[3], position);
    CopyVector((VEC3 *)&card->matrix.row[0], direction);
    Cross((VEC3 *)&card->matrix.row[1], &swing, (VEC3 *)&card->matrix.row[0]);
    Normalize((VEC3 *)&card->matrix.row[1]);
    Cross((VEC3 *)&card->matrix.row[2], (VEC3 *)&card->matrix.row[0], (VEC3 *)&card->matrix.row[1]);
    if (rand() & 1)
        Negate((VEC3 *)&card->matrix.row[2]);
    card->phase = rand() % 15 + 1;
    card->matrix.row[0].w = 0.0f;
    card->matrix.row[1].w = 0.0f;
    card->matrix.row[2].w = 0.0f;
    card->matrix.row[3].w = 1.0f;
    CopyVector(&state->lastPos, position);
    state->frame = D_L11_00284D7C.next;
    D_L11_00284D7C.next = (D_L11_00284D7C.next + 1) % 6;
    AddTransient(&state->link, GetCollisionAttributes(card));
}
