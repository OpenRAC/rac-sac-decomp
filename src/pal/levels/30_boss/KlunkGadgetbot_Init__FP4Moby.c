/* KlunkGadgetbot_Init__FP4Moby -- 672 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a gadgetbot: gives it its health, a random bobbing speed, its fire card and
 * animation, and enters it in the dynamic world grid.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 left;                      /* 0x00 */
    float leftW;
    VEC3 up;                        /* 0x10 */
    float upW;
    VEC3 at;                        /* 0x20 */
    float atW;
    VEC3 pos;                       /* 0x30 */
    float posW;
} MATRIX4;

/* A point turned round a circle by a fixed angle each frame. */
typedef struct Oscillator {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Oscillator;

struct Moby;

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

typedef struct AnimSet {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *self); /* 0xB0 */
} AnimSet;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct FireCard {
    char pad_00[0x280];
} FireCard;

typedef struct GadgetbotState {
    float health;                   /* 0x00 */
    int unk_04;
    VEC3 velocity;                  /* 0x08 */
    float startHeight;              /* 0x14 */
    VEC3 offset;                    /* 0x18 */
    VEC3 target;                    /* 0x24 */
    Oscillator bob;                 /* 0x30 */
    WorldGridTransientLink link;    /* 0x40 */
    FireCard fire;                  /* 0x58 */
    void *effects;                  /* 0x2D8 */
} GadgetbotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    AnimSet *anims;                 /* 0x48 */
    char pad_4C[0xC];
    GadgetbotState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

struct FireCardConfig;

extern const struct FireCardConfig D_L30_00298C68;
extern WorldGrid G_dynaGrid[];
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void KlunkGadetbot_PostAnim__FP4Moby(Moby *self);
extern void FireCard_Start__FP8FireCardPC14FireCardConfigPC7MATRIX4b(
    FireCard *card, const struct FireCardConfig *config, const MATRIX4 *matrix, int on);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                                        int a, int b, float speed);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y,
                                                              float z);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

/* Sine and cosine of an angle within half a turn. */
static __inline__ void SinCos(float angle, float *outSin, float *outCos)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *outSin = s;
    *outCos = c;
}

static __inline__ void StartOscillator(Oscillator *osc, float angle)
{
    SinCos(angle, &osc->stepSin, &osc->stepCos);
    osc->x = 1.0f;
    osc->y = 0.0f;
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

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max,
                                                                   attributes);
}

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int KlunkGadgetbot_Init__FP4Moby(Moby *self)
{
    GadgetbotState *state = self->state;

    self->anims->postAnim = KlunkGadetbot_PostAnim__FP4Moby;
    Set(&state->velocity, 0.0f, 0.0f, 0.0f);
    state->startHeight = self->matrix.pos.y;
    StartOscillator(&state->bob, (Random() * 2.0f + 0.5f) * (1.0f / 25.0f));
    FireCard_Start__FP8FireCardPC14FireCardConfigPC7MATRIX4b(&state->fire, &D_L30_00298C68,
                                                             &self->matrix, 1);
    self->timer = 0.0f;
    self->mode = 1;
    MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 8, 0.125f, 0, 1, 0.0f);
    state->health = 50.0f;
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.3f, 1.3f, 1.3f);
    InitLink(&state->link, self);
    AddLink(&state->link, GetCollisionAttributes(self) | 0x10);
    state->effects = 0;
    return 1;
}
