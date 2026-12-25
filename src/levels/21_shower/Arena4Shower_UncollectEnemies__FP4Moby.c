/* Arena4Shower_UncollectEnemies__FP4Moby -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the enemies caught in the shower: each goes back to the default state of its
 * state machine and leaves the list. Then throws one to three pieces of trash out of the
 * shower. As in the retail code, the start position is also stored in a vector of its own
 * that is not read again. The pieces of trash that the spawn calls return are not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct State State;
typedef struct StateMachine StateMachine;

typedef struct EnemyVtable {
    char pad_00[0x30];
    short getMachineDelta;          /* 0x30 */
    short getMachineIndex;          /* 0x32 */
    StateMachine *(*getStateMachine)(void *self); /* 0x34 */
} EnemyVtable;

typedef struct Enemy {
    int unk_00;                     /* 0x00 */
    const EnemyVtable *vtable;      /* 0x04 */
} Enemy;

typedef struct MobyFunctions {
    char pad_00[0x28];
    void (*release)(Moby *moby);    /* 0x28 */
    char pad_2C[0x10];
    unsigned int flags;             /* 0x3C */
} MobyFunctions;

typedef struct MobyType {
    char pad_00[0x10];
    MobyFunctions *functions;       /* 0x10 */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
};

typedef struct SpawnSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} SpawnSlot;

typedef struct SpawnerState {
    SpawnSlot slots[12];            /* 0x00 */
} SpawnerState;

typedef struct Spawner {
    char pad_00[0x58];
    SpawnerState *state;            /* 0x58 */
} Spawner;

typedef struct ShowerParams {
    Moby *drain;                    /* 0x00 */
    Spawner *spawner;               /* 0x04 */
} ShowerParams;

typedef struct ShowerState {
    char pad_00[0x18];
    Moby *caught[12];               /* 0x18 */
    unsigned int caughtCount;       /* 0x48 */
} ShowerState;

extern int rand(void);
extern float sqrtf(float x);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern Moby *Arena4Trash_Spawn__FPC7MATRIX4PC4VEC3(const MATRIX4 *matrix, const VEC3 *velocity);

static __inline__ Enemy *GetEnemy(Moby *moby)
{
    return moby->type->functions->flags & 0x10000 ? moby->state : 0;
}

static __inline__ StateMachine *GetStateMachine(Enemy *enemy)
{
    return enemy->vtable->getStateMachine((char *)enemy + enemy->vtable->getMachineDelta);
}

/* A random number from 0 to n - 1. */
static __inline__ int RandomInt(int n)
{
    return rand() % n;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.65661287e-10f * range + low;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC4 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ void SetPosition(VEC4 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleTo(VEC3 *out, const VEC4 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void SetLength(VEC3 *out, const VEC4 *a, float length)
{
    ScaleTo(out, a, length / Length(a));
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

void Arena4Shower_UncollectEnemies__FP4Moby(Moby *self)
{
    ShowerParams *params = self->params;
    ShowerState *state = self->state;
    VEC3 pos;
    MATRIX4 matrix;
    VEC3 velocity;
    unsigned int count;
    unsigned int k;
    int i;

    for (i = 0; i < 12; i++) {
        Moby *moby = params->spawner->state->slots[i].moby;
        unsigned int j;

        for (j = 0; j < state->caughtCount; j++) {
            if (state->caught[j] == moby) {
                StateMachine *machine;

                params->spawner->state->slots[i].flags &= ~8;
                moby->type->functions->release(moby);
                machine = GetStateMachine(GetEnemy(moby));
                SetActiveState__12StateMachineP5State(machine, GetDesiredStateDefault__12StateMachine(machine));
                state->caughtCount--;
                state->caught[j] = state->caught[state->caughtCount];
                break;
            }
        }
    }

    Copy(&pos, &self->matrix.row[3]);
    AddScaled(&pos, &self->matrix.row[2], -3.6500001f);
    AddScaled(&pos, &self->matrix.row[1], 3.49600005f);
    CopyMatrix(&matrix, &self->matrix);
    SetPosition(&matrix.row[3], &pos);
    count = RandomInt(3) + 1;
    for (k = 1; k <= count; k++) {
        SetLength(&velocity, &self->matrix.row[2], RandomRange(0.15f, 0.3f));
        Arena4Trash_Spawn__FPC7MATRIX4PC4VEC3(&matrix, &velocity);
    }
}
