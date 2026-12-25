/* Lvl07Camera_Init__FP4Moby -- 1232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the flying camera: its navigation, draw distances, hovering motion, health, link to
 * its lower half, state machine and place in the dynamic grid. It patrols only when it was given
 * a path. As in the retail code, the patrol flag is set twice, from the path and then from the mode,
 * the kind of the moby is set twice to the same value, and the result of the constructor call is not used.
 *
 * Adapted from rac-sac-decomp src/levels/21_shower/Arena4Camera_Init__FP4Moby.c.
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

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct PatrolState {
    char pad_00[0x14];
} PatrolState;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *owner;             /* 0x10 */
} StateMachine;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    struct Moby *owner;             /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct CameraState {
    float health;                   /* 0x000 */
    char pad_004[4];
    WorldGridTransientLink link;    /* 0x008 */
    unsigned char controllerIndex;  /* 0x020 */
    char pad_021[3];
    int field_024;                  /* 0x024 */
    int navMeshData;                /* 0x028 */
    MATRIX4 homeMatrix;             /* 0x02C */
    unsigned char patrols;          /* 0x06C */
    char pad_06D[3];
    int field_070;                  /* 0x070 */
    int sound;                      /* 0x074 */
    char pad_078[0xFC];
    unsigned int nextRingFrame;     /* 0x174 */
    unsigned char raysStarted;      /* 0x178 */
    char pad_179[3];
    float bobSin;                   /* 0x17C */
    float bobCos;                   /* 0x180 */
    float stepSin;                  /* 0x184 */
    float stepCos;                  /* 0x188 */
    StateMachine machine;           /* 0x18C */
    State idle;                     /* 0x1A0 */
    PatrolState patrol;             /* 0x1AC */
    State suspicious;               /* 0x1C0 */
    char transient[4];              /* 0x1CC */
} CameraState;

typedef struct CameraParams {
    char pad_00[0x31];
    unsigned char navMode;          /* 0x31 */
    char pad_32[2];
    struct Moby *controller;        /* 0x34 */
    struct Moby *bottom;            /* 0x38 */
    void *path;                     /* 0x3C */
    char pad_40;
    unsigned char usesNavMesh;      /* 0x41 */
    unsigned char canSuspect;       /* 0x42 */
    char pad_43;
    unsigned char drawDistance;     /* 0x44 */
} CameraParams;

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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CameraParams *params;           /* 0x54 */
    CameraState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int field_78 : 16;     /* 0x78 */
    unsigned int kind : 4;
    unsigned int field_7A : 12;
} Moby;

extern unsigned int g_frameCount;
extern int G_levelId;
extern int G_invalidSoundHandle;
extern WorldGrid G_dynaGrid[];
extern const char D_L01_002ACC38[];
extern const char D_L01_002ACC68[];
extern struct {
    int size;
} D_L01_0026C4D8;

extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern CameraState *__18Lvl07CameraContent(CameraState *self);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(CameraParams *nav, Moby *moby, int type, void *data);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int type, unsigned int level, int replay);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, CameraParams *navigate, float radius, float height);
extern void Lvl07CameraBottom_SetCameraTop__FP4MobyT0(Moby *bottom, Moby *top);
extern void Add__12StateMachineP5State(StateMachine *self, void *state);
extern void Init__18Lvl07Camera_PatrolPC14NavigateParams(PatrolState *self, const void *params);
extern void Setup__12StateMachinePvi(StateMachine *self, void *transient, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, void *state);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link,
    const VEC3 *min, const VEC3 *max, unsigned int attributes);

/* A random number from lo to hi. */
static __inline__ int RandInt(int lo, int hi)
{
    int range = hi - lo + 1;

    return lo + rand() % range;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);

    *sine = sqrtf(1.0f - c * c);
    *cosine = c;
}

/* Constructs the content in place. */
static __inline__ CameraState *Construct(CameraState *mem)
{
    if (mem != 0)
        __18Lvl07CameraContent(mem);
    return mem;
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *owner, int kind)
{
    link->kind = kind;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ unsigned int GetAttributes(const Moby *self)
{
    const MobyForm *form = &self->type->forms[self->form];
    unsigned int attributes = (self->flags & 0x1420) | 1 | (form->unk_0C != 0 ? 0x80 : 0);

    if (form->unk_10 != 0)
        attributes |= 0x100;
    if (form->unk_14 != 0)
        attributes |= 0x200;
    if (self->type->category == 1)
        attributes |= 0x800;
    if ((self->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

static __inline__ void LinkToGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
}

int Lvl07Camera_Init__FP4Moby(Moby *self)
{
    CameraParams *params = self->params;
    CameraState *state = Construct(self->state);
    StateMachine *machine;

    if (params->bottom == 0)
        return 0;
    if (params->controller == 0)
        return 0;
    if (params->usesNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navMeshData, &self->matrix.row[3]);
        if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1, &state->navMeshData))
            return 0;
    } else {
        if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0))
            return 0;
    }

    params->navMode = 3;
    self->kind = 2;
    self->flags |= 0x1000;
    self->drawDistance = params->drawDistance;
    self->updateDistance = params->drawDistance;
    params->bottom->updateDistance = params->drawDistance;
    SinCos(3.14159274f, &state->bobSin, &state->bobCos);
    SinCos(0.1f, &state->stepSin, &state->stepCos);
    CopyMatrix(&state->homeMatrix, &self->matrix);
    state->patrols = params->path != 0;
    state->nextRingFrame = g_frameCount + RandInt(4, 7);
    state->raysStarted = 0;
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xA9567C59, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    state->field_024 = 0;
    state->controllerIndex = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, params, 0.75f, 0.75f);
    Lvl07CameraBottom_SetCameraTop__FP4MobyT0(params->bottom, self);
    state->field_070 = 0;

    Add__12StateMachineP5State(&state->machine, &state->idle);
    if (params->path != 0) {
        self->mode = 1;
        Add__12StateMachineP5State(&state->machine, &state->patrol);
        if (G_levelId == 1)
            Init__18Lvl07Camera_PatrolPC14NavigateParams(&state->patrol, D_L01_002ACC68);
        else
            Init__18Lvl07Camera_PatrolPC14NavigateParams(&state->patrol, D_L01_002ACC38);
    }
    if (params->canSuspect)
        Add__12StateMachineP5State(&state->machine, &state->suspicious);
    machine = &state->machine;
    machine->owner = self;
    Setup__12StateMachinePvi(machine, state->transient, D_L01_0026C4D8.size);
    SetActiveState__12StateMachineP5State(machine, &state->idle);
    state->patrols = self->mode == 1;
    state->sound = G_invalidSoundHandle;
    InitLink(&state->link, self, 2);
    LinkToGrid(&state->link, GetAttributes(self) | 0x10);
    self->groupMask = 2;
    self->kind = 2;
    return 1;
}
