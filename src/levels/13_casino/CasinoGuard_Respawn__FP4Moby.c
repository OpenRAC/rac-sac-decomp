/* CasinoGuard_Respawn__FP4Moby -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings a casino guard back: clears its marks at the guard controller, puts it into
 * the world grid and back at its spawn point, restores its health and returns it
 * to the idle state.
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

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct StateMachine {
    char pad_00[0xF4];
} StateMachine;

typedef struct State {
    char pad_00[0x38];
} State;

/* One guard's record in the controller that commands it. */
typedef struct GuardRecord {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} GuardRecord;

typedef struct GuardController {
    GuardRecord guards[12];         /* 0x000 */
    char pad_180[0x14];
    unsigned char activeCount;      /* 0x194 */
} GuardController;

typedef struct CasinoGuardParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
    char pad_3C[0xC];
    Moby *spawnPoint;               /* 0x48 */
} CasinoGuardParams;

typedef struct CasinoGuardState {
    float health;                   /* 0x000 */
    char pad_04[4];
    WorldGridTransientLink link;    /* 0x008 */
    char pad_20[0x34];
    unsigned char record;           /* 0x054 */
    char pad_55[0x3F];
    unsigned char field_94;         /* 0x094 */
    char pad_95[0x43];
    unsigned char field_D8;         /* 0x0D8 */
    unsigned char field_D9;         /* 0x0D9 */
    char pad_DA[2];
    int field_DC;                   /* 0x0DC */
    char pad_E0[4];
    StateMachine machine;           /* 0x0E4 */
    State idle;                     /* 0x1D8 */
} CasinoGuardState;

struct Navigate;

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
extern int G_levelId;
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *navigate,
                                                         VEC4 *position, unsigned char *changed,
                                                         unsigned int mask);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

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

static __inline__ void CopyMatrix(MATRIX4 *to, const MATRIX4 *from)
{
    to->row[2].x = from->row[2].x;
    to->row[2].y = from->row[2].y;
    to->row[2].z = from->row[2].z;
    to->row[2].w = from->row[2].w;
    to->row[0].x = from->row[0].x;
    to->row[0].y = from->row[0].y;
    to->row[0].z = from->row[0].z;
    to->row[0].w = from->row[0].w;
    to->row[1].x = from->row[1].x;
    to->row[1].y = from->row[1].y;
    to->row[1].z = from->row[1].z;
    to->row[1].w = from->row[1].w;
    to->row[3].x = from->row[3].x;
    to->row[3].y = from->row[3].y;
    to->row[3].z = from->row[3].z;
    to->row[3].w = from->row[3].w;
}

static __inline__ void ClearGuardFlags(GuardController *controller, unsigned char index, int mask)
{
    GuardRecord *record = &controller->guards[index];

    record->flags &= ~mask;
}

void CasinoGuard_Respawn__FP4Moby(Moby *self)
{
    CasinoGuardParams *params = self->params;
    CasinoGuardState *state = self->state;

    self->flags &= ~0x20;
    ClearGuardFlags(params->controller->state, state->record, 4);
    ClearGuardFlags(params->controller->state, state->record, 0x10);
    AddTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
    CopyMatrix(&self->matrix, &params->spawnPoint->matrix);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi((const struct Navigate *)params, &self->matrix.row[3], 0, 4);
    MOBY_Moved__FP4Moby(self);
    state->field_D9 = 0;
    state->field_DC = 0;
    state->field_D8 = 0;
    state->field_94 = 0;
    state->health = ENEMYSTATS_GetHealth__FUiUib(0x5C069615, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    SetActiveState__12StateMachineP5State(&state->machine, &state->idle);
}
