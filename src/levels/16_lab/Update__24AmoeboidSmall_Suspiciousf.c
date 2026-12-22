/* Update__24AmoeboidSmall_Suspiciousf -- 772 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a suspicious enemy look around: it walks to a random point near its home,
 * waits there for a while, then picks the next point.
 */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct Navigate {
    VEC2 target;                            /* 0x00 */
} Navigate;

struct NavigateParams;

typedef struct EnemyData {
    char pad_00[0x48];
    VEC2 home;                              /* 0x48 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
} Moby;

/* What the current state keeps between two frames. */
typedef struct SuspiciousMemory {
    u8 step;                                /* 0x00 */
    float waitTime;                         /* 0x04 */
} SuspiciousMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspiciousMemory *memory;               /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct SuspiciousParams {
    u32 walkAnim;                           /* 0x00 */
    u32 waitAnim;                           /* 0x04 */
    float waitTime;                         /* 0x08 */
    const struct NavigateParams *navigate;  /* 0x0C */
} SuspiciousParams;

typedef struct AmoeboidSmall_Suspicious {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const SuspiciousParams *params;         /* 0x0C */
    Navigate *navigate;                     /* 0x10 */
} AmoeboidSmall_Suspicious;

extern const float D_L16_00275C80;
extern float G_yClampDist;
extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *dst, int value, u32 size);
extern void SetTargetPos__24AmoeboidSmall_Suspicious(AmoeboidSmall_Suspicious *self);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, u32 flags, float yClamp);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, u32 anim, float time, int restart, int loop, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, u32 flags);

static __inline__ float RandomIn(float min, float max)
{
    float range = max - min;
    float amount = (float)rand() * 4.656612873077393e-10f;

    return min + range * amount;
}

static __inline__ float DistanceSq(const VEC2 *a, const VEC2 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;

    return dx * dx + dy * dy;
}

static __inline__ void Walk(AmoeboidSmall_Suspicious *self, SuspiciousMemory *memory, Moby *moby)
{
    if (!Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->params->navigate, 0, G_yClampDist)) {
        memory->step = 1;
        memory->waitTime = self->params->waitTime;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->waitAnim, 0.125f, 0, 1, 0.0f);
    }
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.3f, 0.3f, 0);
    MOBY_Moved__FP4Moby(moby);
}

void Update__24AmoeboidSmall_Suspiciousf(AmoeboidSmall_Suspicious *self, float dt)
{
    SuspiciousMemory *memory = self->machine->memory;
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;

    switch (memory->step) {
    case 0:
        if (DistanceSq(&data->home, &self->navigate->target) > D_L16_00275C80 * D_L16_00275C80) {
            SetTargetPos__24AmoeboidSmall_Suspicious(self);
        }
        Walk(self, memory, moby);
        break;
    case 1:
        memory->waitTime -= dt;
        if (memory->waitTime <= 0.0f) {
            VEC3 pos;
            float limit;

            memset(&pos, 0, sizeof(pos));
            pos.z = RandomIn(-D_L16_00275C80, D_L16_00275C80);
            limit = sqrtf(D_L16_00275C80 * D_L16_00275C80 - pos.z * pos.z);
            pos.x = RandomIn(-limit, limit);
            pos.x += data->home.x;
            pos.z += data->home.y;
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 0);
            memory->step = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->walkAnim, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 2:
        Walk(self, memory, moby);
        break;
    }
}
