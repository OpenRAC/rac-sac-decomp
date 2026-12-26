/* OperaAlienLarge_Update__FP4Mobyf -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the state machine of the large opera alien, leaves a decal on the ground
 * every fourth frame while one particular state is active and damages breakables nearby.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x20];
} StateMachine;

typedef struct OperaAlienLargeState {
    char pad_00[0x38];
    StateMachine machine;           /* 0x38 */
    char pad_60[0x50];
    State state_B0;                 /* 0xB0 */
} OperaAlienLargeState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    OperaAlienLargeState *state;   /* 0x58 */
} Moby;

struct DECAL_CSRampConfig;
struct DECAL_CircleVolume;

typedef struct DECAL_CSRampEmitter {
    const struct DECAL_CSRampConfig *config;    /* 0x00 */
    const struct DECAL_CircleVolume *volume;    /* 0x04 */
    const VEC3 *center;             /* 0x08 */
    const VEC3 *axisX;              /* 0x0C */
    const VEC3 *axisY;              /* 0x10 */
    const void *parent;             /* 0x14 */
} DECAL_CSRampEmitter;

extern unsigned int g_frameCount;
extern const struct DECAL_CSRampConfig D_L18_00213FC0;
extern const struct DECAL_CircleVolume D_L18_00213FE0;
extern int D_L18_00213EEC;

extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count,
                                                        float age, float step);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height, unsigned int flags);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Leaves one decal just above the ground under the object. */
static __inline__ void EmitDecal(const Moby *moby)
{
    DECAL_CSRampEmitter emitter;
    VEC3 pos;

    emitter.config = &D_L18_00213FC0;
    emitter.axisX = (const VEC3 *)&moby->matrix.row[2];
    emitter.parent = 0;
    emitter.axisY = (const VEC3 *)&moby->matrix.row[0];
    CopyVec3(&pos, (const VEC3 *)&moby->matrix.row[3]);
    pos.y += 0.1f;
    emitter.center = &pos;
    emitter.volume = &D_L18_00213FE0;
    EmitParticles__FiPC19DECAL_CSRampEmitteriff(D_L18_00213EEC, &emitter, 1, 0.0f, 0.0f);
}

void OperaAlienLarge_Update__FP4Mobyf(Moby *self, float dt)
{
    OperaAlienLargeState *state = self->state;
    StateMachine *machine = &state->machine;

    Update__12StateMachinef(machine, dt);
    if (machine->current == &state->state_B0 && (g_frameCount & 3) == 0)
        EmitDecal(self);
    GU_DamageBreakables__FPC7MATRIX4ffUi(&self->matrix, 1.0f, 6.0f, 0);
}
