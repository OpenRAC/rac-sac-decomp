/* HideObject_End__FP4Moby -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the player out of a hiding object: gives control back to the player, puts the
 * object into the world grid again and destroys the disguise props.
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
    char pad_08[0x43];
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
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct State *active;           /* 0x04 */
    char pad_08[0xEC];
} StateMachine;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct AnimTranslator {
    char pad_00[4];
} AnimTranslator;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 position;                  /* 0x030 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[4];
    int flags_268;                  /* 0x268 */
    char pad_26C[0x150];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0x2EC];
    int flags_6AC;                  /* 0x6AC */
    char pad_6B0[0x3FC];
    void *damageOverride;           /* 0xAAC */
    char pad_AB0[4];
    StateMachine machine;           /* 0xAB4 */
    State state_BA8;                /* 0xBA8 */
    char pad_BB4[0x88];
    State state_C3C;                /* 0xC3C */
    State state_C48;                /* 0xC48 */
    State state_C54;                /* 0xC54 */
    char pad_C60[0x58];
    State hidden;                   /* 0xCB8 */
    char pad_CC4[0x3C];
    State state_D00;                /* 0xD00 */
    char pad_D0C[0x448];
    AnimTranslator translator;      /* 0x1154 */
} PLAYER;

/* An object's own entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern PLAYER *g_pActivePlayer;
extern Moby *D_L01_0026BB7C;
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

typedef struct HideObjectState {
    WorldGridIntersectResult link;  /* 0x00 */
    char pad_08[4];
    Moby *props[2];                 /* 0x0C */
} HideObjectState;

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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddBounded(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertBounded(link, &min, &max, attributes, SelectGrid(&min, &max));
}

void HideObject_End__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    HideObjectState *state = self->state;

    AnimTranslator_Stop__FP14AnimTranslator(&player->translator);
    SetActiveState__12StateMachineP5State(&player->machine, 0);
    player->flags_6AC &= ~0x20;
    AddBounded(&state->link, GetCollisionAttributes(self));
    self->mode = 0;
    player->damageOverride = 0;
    player->flags_268 &= ~2;
    if (state->props[0] != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->props[0], 1, 1, 1);
        state->props[0] = 0;
    }
    if (state->props[1] != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->props[1], 1, 1, 1);
        state->props[0] = 0;
    }
    self->drawFlags = 0;
    D_L01_0026BB7C = 0;
}
