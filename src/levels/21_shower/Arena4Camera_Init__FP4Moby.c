/* Arena4Camera_Init__FP4Moby -- 840 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the flying camera: its navigation, draw distances, hovering motion, link to its lower
 * half and state machine. One of its mesh groups starts hidden, and it patrols only when it was
 * given a path. As in the retail code, the patrol flag is set twice: from the path, then from the mode.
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

typedef struct CameraState {
    float distance;                 /* 0x000 */
    char pad_004[8];
    int field_00C;                  /* 0x00C */
    int navMeshData;                /* 0x010 */
    MATRIX4 homeMatrix;             /* 0x014 */
    unsigned char patrols;          /* 0x054 */
    char pad_055[3];
    int field_058;                  /* 0x058 */
    char pad_05C[0xFC];
    unsigned int nextRingFrame;     /* 0x158 */
    unsigned char raysStarted;      /* 0x15C */
    unsigned char field_15D;        /* 0x15D */
    char pad_15E[2];
    float bobSin;                   /* 0x160 */
    float bobCos;                   /* 0x164 */
    float stepSin;                  /* 0x168 */
    float stepCos;                  /* 0x16C */
    StateMachine machine;           /* 0x170 */
    State idle;                     /* 0x184 */
    PatrolState patrol;             /* 0x190 */
    State returnHome;               /* 0x1A4 */
    State respawn;                  /* 0x1B0 */
    char transient[4];              /* 0x1BC */
} CameraState;

typedef struct CameraParams {
    char pad_00[0x31];
    unsigned char navMode;          /* 0x31 */
    char pad_32[2];
    struct Moby *bottom;            /* 0x34 */
    void *path;                     /* 0x38 */
    char pad_3C;
    unsigned char usesNavMesh;      /* 0x3D */
    char pad_3E[2];
    unsigned char drawDistance;     /* 0x40 */
} CameraParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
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
extern const char D_L21_002CC0B8[];
extern struct {
    int size;
} D_L21_0028D100;

extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern CameraState *__19Arena4CameraContent(CameraState *self);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(CameraParams *nav, Moby *moby, int type, void *data);
extern void Arena4CameraBottom_SetCameraTop__FP4MobyT0(Moby *bottom, Moby *top);
extern void Add__12StateMachineP5State(StateMachine *self, void *state);
extern void Init__19Arena4Camera_PatrolPC14NavigateParams(PatrolState *self, const void *params);
extern void Setup__12StateMachinePvi(StateMachine *self, void *transient, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, void *state);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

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
        __19Arena4CameraContent(mem);
    return mem;
}

int Arena4Camera_Init__FP4Moby(Moby *self)
{
    CameraParams *params = self->params;
    CameraState *state = Construct(self->state);
    StateMachine *machine;

    if (params->bottom == 0)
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
    state->distance = 99999.0f;
    state->raysStarted = 0;
    state->field_00C = 0;
    Arena4CameraBottom_SetCameraTop__FP4MobyT0(params->bottom, self);
    state->field_058 = 0;

    machine = &state->machine;
    Add__12StateMachineP5State(machine, &state->respawn);
    Add__12StateMachineP5State(machine, &state->idle);
    if (params->path != 0) {
        self->mode = 1;
        Add__12StateMachineP5State(machine, &state->patrol);
        Init__19Arena4Camera_PatrolPC14NavigateParams(&state->patrol, D_L21_002CC0B8);
    }
    Add__12StateMachineP5State(machine, &state->returnHome);
    machine->owner = self;
    Setup__12StateMachinePvi(machine, state->transient, D_L21_0028D100.size);
    SetActiveState__12StateMachineP5State(machine, &state->idle);
    state->patrols = self->mode == 1;
    state->field_15D = 1;
    self->flags |= 0x20;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 0);
    return 1;
}
