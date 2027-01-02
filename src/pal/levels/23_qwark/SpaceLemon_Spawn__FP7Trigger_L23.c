/* SpaceLemon_Spawn__FP7Trigger -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns a space lemon for a trigger at the place of one of the lemons of the
 * level, picked at random among those that are not in use, and enters it into
 * the dynamic world grid. Returns whether a lemon was created.
 * All ten draws are made even when a free place was found; the last free one counts.
 * The number of lemons is tested again before each draw, after the test that leaves
 * the function when there are none.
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
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[4];
    struct Moby *instances;         /* 0x0C */
    char pad_10[0x2C];
    int instanceCount;              /* 0x3C */
    char pad_40[0xB];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[8];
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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

struct Trigger;

typedef struct LemonState {
    WorldGridTransientLink link;    /* 0x00 */
    char pad_18[0xC];
    float velocityY;                /* 0x24 */
    float speed;                    /* 0x28 */
    float travelled;                /* 0x2C */
    float bounce;                   /* 0x30 */
    struct Trigger *trigger;        /* 0x34 */
    unsigned char place;            /* 0x38 */
} LemonState;

/* The space lemon type, whose instances mark the places. */
typedef struct LemonTypeRef {
    MobyType *type;                 /* 0x00 */
} LemonTypeRef;

extern LemonTypeRef D_L23_0020CB80;

extern int rand(void);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid,
                                                           const MATRIX4 *mtx, unsigned int flags, void *data);

static __inline__ int RandomInt(int min, int max)
{
    int range = max - min;

    if (range != 0)
        return min + rand() % range;
    return min;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Draws a random place and tells whether a living lemon holds it. */
#define DRAW_PLACE(index, taken, set) \
    do { \
        (index) = RandomInt(0, D_L23_0020CB80.type->instanceCount); \
        (taken) = ((set) >> (index)) & 1; \
    } while (0)

int SpaceLemon_Spawn__FP7Trigger(struct Trigger *trigger)
{
    unsigned char used = 0;
    const Moby *place;
    Moby *lemon;
    LemonState *state;

    {
        unsigned int i;

        for (i = 0; i < D_L23_0020CB80.type->instanceCount; i++) {
            const Moby *instance = &D_L23_0020CB80.type->instances[i];

            if (instance->flags & 1)
                used |= 1 << ((LemonState *)instance->state)->place;
        }
    }
    if (D_L23_0020CB80.type->instanceCount == 0)
        return 0;
    place = 0;
    {
        unsigned int i;

        for (i = 0; i < 10; i++) {
            int index;
            int taken;

            DRAW_PLACE(index, taken, used);
            if (!taken)
                place = &D_L23_0020CB80.type->instances[index];
        }
    }
    if (place == 0)
        return 0;
    lemon = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(
        D_L23_0020CB80.type, 0xA3B41E8A, LEVEL_GetBackupMobyMatrix__FPC4Moby(place), 0xFF, 0);
    if (lemon == 0)
        return 0;
    state = lemon->state;
    state->velocityY = 0.0f;
    state->speed = 20.0f * (1.0f / 25.0f);
    state->travelled = 0.0f;
    state->bounce = -1.0f;
    state->trigger = trigger;
    state->place = place - D_L23_0020CB80.type->instances;
    InitTransient(&state->link, lemon);
    AddTransient(&state->link, GetCollisionAttributes(lemon));
    lemon->target = 0;
    lemon->mode = 0;
    lemon->phase = 0;
    return 1;
}
