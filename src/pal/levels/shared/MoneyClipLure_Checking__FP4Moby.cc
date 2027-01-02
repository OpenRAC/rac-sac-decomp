/* MoneyClipLure_Checking__FP4Moby -- 1084 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the money clip attract enemies: finds the ones close to it that can be lured and do not
 * look away, tells them about the clip and remembers them. The first catch plays a sound, shortens
 * the clip's life and shows a flash.
 *
 * Without effect: Normalize() copies a vector that is too short to its output, and it is called
 * here with the same vector as input and output, so the compiler removes that copy. It only shows
 * in the registers of the x and y differences, which stay occupied until behind the length test.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Method {
    short offset;
    short index;
    void *(*call)(void *self);
} Method;

typedef struct LureTargetTable {
    char pad_00[0x60];
    Method canBeLured;                      /* 0x60 */
} LureTargetTable;

typedef struct LureTarget {
    char pad_00[8];
    const LureTargetTable *table;           /* 0x08 */
} LureTarget;

typedef struct StateMachineOwner {
    int unk_00;
    LureTarget *target;                     /* 0x04 */
} StateMachineOwner;

typedef struct BehaviorTable {
    char pad_00[8];
    Method getMachine;                      /* 0x08 */
} BehaviorTable;

/* The part all enemies have at the start of their state. */
typedef struct Behavior {
    float health;                           /* 0x00 */
    const BehaviorTable *table;             /* 0x04 */
} Behavior;

struct Moby;

typedef struct MobyClass {
    char pad_00[0x10];
    void (*notify)(struct Moby *self, int event, int a, float damage, const VEC3 *pos, const VEC4 *dir, struct Moby *source);
                                            /* 0x10 */
    char pad_14[0x28];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;                  /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    float pad_2C;
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
    const MobyType *type;                   /* 0x40 */
    char pad_44[0x14];
    void *state;                            /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct MoverMoby {
    char pad_00[0x74];
} MoverMoby;

typedef struct MoneyClipLureState {
    Moby *lured[16];                        /* 0x00 */
    unsigned int numLured;                  /* 0x40 */
    char pad_44[0x24];
    MoverMoby mover;                        /* 0x68 */
    unsigned char flashed;                  /* 0xDC */
} MoneyClipLureState;

typedef struct AudioEventParams {
    float volume;                           /* 0x00 */
    float pitch;                            /* 0x04 */
    float near;                             /* 0x08 */
    float far;                              /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    unsigned char unk_14;                   /* 0x14 */
} AudioEventParams;

typedef struct SOUND_ASSET_HANDLE {
    int bank;
    int index;
} SOUND_ASSET_HANDLE;

struct FlashConfig;

typedef struct Flash {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const FlashConfig *config;              /* 0x10 */
} Flash;

extern "C" {
extern const AudioEventParams D_L01_002AD3E0;   /* the sound the enemies hear */
extern const float D_L01_003B07FC;              /* the cosine from which on an enemy looks away */
extern const SOUND_ASSET_HANDLE D_L01_003B08E8; /* the first catch */
extern const int D_L01_0026C678;                /* particle system of the flash */
extern const FlashConfig D_L01_0026C680;

extern float sqrtf(float x);
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float volume, float pitch, float near, float far,
    const VEC3 *pos, unsigned int flags, int a);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max,
    const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float range, unsigned char b, int c);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MoneyClipLure_UpdateEffects__FP4Moby(Moby *self);
extern void MoneyClipLure_PreDrawCallback__FP4Moby(Moby *self);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *),
    int stage);
extern void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *mover);
}

static __inline__ float Sqrt(float x) { return sqrtf(x); }

static __inline__ void PlayEvent(const AudioEventParams *event, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(event->volume, event->pitch, event->near, event->far, pos, event->flags,
        event->unk_14);
}

static __inline__ Behavior *GetBehavior(Moby *moby)
{
    return (moby->type->info->flags & 0x4000) ? (Behavior *)moby->state : 0;
}

static __inline__ StateMachineOwner *GetMachine(Behavior *behavior)
{
    return (StateMachineOwner *)behavior->table->getMachine.call((char *)behavior + behavior->table->getMachine.offset);
}

static __inline__ int CanBeLured(LureTarget *target)
{
    return target->table->canBeLured.call((char *)target + target->table->canBeLured.offset) != 0;
}

static __inline__ int IsLured(const MoneyClipLureState *state, const Moby *moby)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < state->numLured; i++) {
        if (moby == state->lured[i])
            found = 1;
    }
    return found;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Writes the vector with a length of one unit and returns the length it had. A vector that is
 * too short is copied as it is. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        Copy(out, v);
        return 0.0f;
    }
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    Set(out, scale * v->x, scale * v->y, scale * v->z);
    return length;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ float AtMost(const float *value, float limit)
{
    return *Min(&limit, value);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SpawnFlash(const int *bank, const VEC3 *pos, const FlashConfig *config, float life)
{
    int count;
    Flash *flash = (Flash *)PAR_Emit__FPiii(&count, *bank, 1);

    if (count != 0) {
        flash->life = life;
        flash->pos = *pos;
        flash->config = config;
    }
}

extern "C" void MoneyClipLure_Checking__FP4Moby(Moby *self)
{
    MoneyClipLureState *state = (MoneyClipLureState *)self->state;
    Moby *found[16];
    unsigned int count;
    unsigned int i;

    if (state->numLured == 16)
        return;
    PlayEvent(&D_L01_002AD3E0, &self->pos);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &self->pos, 2.0f,
        0x929, 0x901, 2, 1);
    for (i = 0; i < count; i++) {
        Moby *enemy = found[i];
        Behavior *behavior = GetBehavior(enemy);
        StateMachineOwner *machine;
        VEC4 dir;

        if (behavior == 0)
            continue;
        machine = GetMachine(behavior);
        if (machine == 0 || machine->target == 0)
            continue;
        if (!CanBeLured(machine->target))
            continue;
        if (IsLured(state, enemy))
            continue;
        Subtract((VEC3 *)&dir, &enemy->pos, &self->pos);
        dir.w = 1.0f;
        if (Normalize((VEC3 *)&dir, (VEC3 *)&dir) == 0.0f)
            continue;
        if (dir.x * enemy->forward.x + dir.z * enemy->forward.z >= D_L01_003B07FC)
            continue;
        if (enemy->type->info->notify != 0)
            enemy->type->info->notify(enemy, 0x13, 0, 0.0f, &self->pos, &dir, self);
        state->lured[state->numLured++] = enemy;
    }
    if (state->numLured != 0 && !state->flashed) {
        VEC3 pos;

        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B08E8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->flashed = 1;
        self->timer = AtMost(&self->timer, 250.0f);
        AddScaled(&pos, &self->pos, &self->forward, 0.24f);
        SpawnFlash(&D_L01_0026C678, &pos, &D_L01_0026C680, 1.0f);
    }
    MoneyClipLure_UpdateEffects__FP4Moby(self);
    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, MoneyClipLure_PreDrawCallback__FP4Moby, 1);
    MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
}
