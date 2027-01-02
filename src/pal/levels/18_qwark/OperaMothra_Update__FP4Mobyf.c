/* OperaMothra_Update__FP4Mobyf -- 5596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the opera moth through its fight: it waits for enough butterflies, comes down to the
 * stage, picks an attack, runs the mine laser or the laser sweep, and when beaten spins its
 * wings, bursts and is carried away. Its two wings are placed at the end of every step.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } v;
} AVec3;

typedef struct AMtx { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ObjectColor {
    unsigned char c[4];
} ObjectColor;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long unk_A0_35 : 6;
    unsigned long opacity : 8;
    unsigned long unk_A0_49 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    unsigned int hiddenParts;           /* 0x118 */
    char pad_11C[0x14];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC4 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX4 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx(&m, matrix);
    scaled = 0;
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled) {
        SetScale(object, &scale);
    } else if (object->def->hash == 0x6B11F90E) {
        SetScale(object, &_10AVec3Const$ONE);
    }
    SetMatrix(object, &m);
}

typedef struct VEC2 { float x, y; } VEC2;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                      /* 0x0C */
    int blocksPlayer;                   /* 0x10 */
    int blocksCamera;                   /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                    /* 0x04 */
    char pad_08[0x43];
    unsigned char category;             /* 0x4B */
} MobyType;

struct Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;               /* 0x00 */
    unsigned char kind;                 /* 0x02 */
    unsigned char grid;                 /* 0x03 */
    const struct Moby *owner;           /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid { char data[0x68]; } WorldGrid;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct Line_Group { char pad_00[0x60]; } Line_Group;

typedef struct EnergyChargeGroup {
    char pad_00[0x28];
    Line_Group lines[2];                /* 0x28 */
    char pad_E8[0x24];
} EnergyChargeGroup;

typedef struct MothraParams {
    int wave;                           /* 0x00 */
    unsigned int butterfliesNeeded;     /* 0x04 */
} MothraParams;

typedef struct MothraState {
    float health;                       /* 0x000 */
    char pad_004[4];
    WorldGridIntersectResult link;      /* 0x008 */
    char pad_010[0x48];
    EnergyChargeGroup charge;           /* 0x058 */
    struct Moby *leftWing;              /* 0x164 */
    struct Moby *rightWing;             /* 0x168 */
    float swing;                        /* 0x16C */
    float swingRate;                    /* 0x170 */
    float baseHeight;                   /* 0x174 */
    float chargeTime;                   /* 0x178 */
    unsigned int sound;                 /* 0x17C */
    unsigned int laserSound;            /* 0x180 */
    unsigned char laserActive;          /* 0x184 */
    unsigned char shotCount;            /* 0x185 */
    unsigned char flapDirection;        /* 0x186 */
    unsigned char useMines;             /* 0x187 */
} MothraState;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    MobyType *type;                     /* 0x40 */
    unsigned char form;                 /* 0x44 */
    unsigned char mode;                 /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad_47[5];
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    MothraParams *params;               /* 0x54 */
    MothraState *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                 /* 0x64 */
    char pad_68[8];
    float time;                         /* 0x70 */
} Moby;

typedef struct FIRESMOKE_SphereEmitter {
    VEC3 center;                        /* 0x00 */
    float radiusMin;                    /* 0x0C */
    float radiusMax;                    /* 0x10 */
    const void *config;                 /* 0x14 */
    const void *motion;                 /* 0x18 */
} FIRESMOKE_SphereEmitter;

typedef struct SparkleEmitter {
    VEC3 center;                        /* 0x00 */
    VEC2 radius;                        /* 0x0C */
    const void *config;                 /* 0x14 */
} SparkleEmitter;

extern WorldGrid G_dynaGrid[2];
extern int G_levelId;
extern unsigned int G_invalidSoundHandle;
extern float g_ob_help_timer;
extern float D_L18_00214450;
extern Moby *D_L18_00214454;
extern int D_L18_00214448;
extern int D_L18_0021444C;
extern const VEC3 D_L18_0024CEE8;
extern const VEC2 D_L18_0024CEF8;
extern const char D_L18_0024CF88[];
extern const char D_L18_0024CFF0[];
extern const char D_L18_0024D028[];
extern const char D_L18_0024D048[];
extern const SoundHandle D_L18_0034AFC0;
extern const SoundHandle D_L18_0034AFD8;
extern const SoundHandle D_L18_0034AFE8;
extern int rand(void);
extern float floorf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern MobyType *GenericTieForm_GetType__Fv(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int name, const MATRIX4 *matrix, unsigned int flags, void *params);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);
extern const Moby *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void HUDMOOTATOR_SetCaptionID__FUi(unsigned int id);
extern void HUDMOOTATOR_Refresh__FfUcf(float charge, unsigned char slot, float time);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int name, unsigned int level, int replay);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int now);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const void *config, float time, const VEC3 *pos);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(int system, const FIRESMOKE_SphereEmitter *emitter, int count, float time, float timeStep);
extern void Sparkle_Emit__FiPC14SparkleEmitteri(int system, const SparkleEmitter *emitter, int count);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern void OperaMothra_FacePlayer__FP4Moby(Moby *self);
extern void OperaMothra_UpdateCamera__FP4Moby(Moby *self);
extern void OperaMothra_FlapWings__FP4Moby(Moby *self);
extern void OperaMothra_StartMineLaser__FP4Moby(Moby *self);
extern void OperaMothra_StartLaserSweep__FP4Moby(Moby *self);
extern void OperaMothra_UpdateMineLaser__FP4Moby(Moby *self);
extern void OperaMothra_UpdateLaserSweep__FP4Moby(Moby *self);
extern void OperaMothra_DrawStrings__F10DRAW_LayerPv(int layer, void *arg);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);

#define POS(moby) ((VEC3 *)&(moby)->matrix.row[3])
#define PLAY_SOUND(sound, pos) \
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&(sound), pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f)

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

/* Turns an offset in the space of a matrix into a world position. */
static __inline__ void LocalToWorld(VEC3 *out, const MATRIX4 *m, const VEC3 *a)
{
    AddScaled(out, (const VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], a->x);
    AddScaled(out, out, (const VEC3 *)&m->row[1], a->y);
    AddScaled(out, out, (const VEC3 *)&m->row[2], a->z);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / (2.0f * 3.14159265f)) + 0.5f) * (2.0f * 3.14159265f);
}

/* A help text comes when the time since the last progress reaches thirty seconds. */
static __inline__ void Restart(float *timer)
{
    *timer = 0.0f;
}

static __inline__ void RefreshBossBar(const MothraState *state)
{
    HUDBOSSBAR_Refresh__FUiffUc(0x1775, ENEMYSTATS_GetHealth__FUiUib(0x2C8CCAC4, G_levelId, GLOBALVARS_IsInReplayMode__Fv()), state->health, 75);
    Restart(&g_ob_help_timer);
}

static __inline__ void StopSound(unsigned int *sound)
{
    if (SOUND_IsHandleValid__FUi(*sound)) {
        SOUND_StopPositionalSound__FUib(*sound, 1);
        *sound = G_invalidSoundHandle;
    }
}

/* Moves a time on and stops it at 1. */
static __inline__ void Advance(Moby *self, float step)
{
    self->time += step;
    if (self->time > 1.0f)
        self->time = 1.0f;
}

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->solidMesh != 0 ? 0x80 : 0);
    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if ((moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

static __inline__ void RemoveFromGrid(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void RemoveLink(WorldGridIntersectResult *link)
{
    RemoveFromGrid(&G_dynaGrid[link->grid], link);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    RemoveLink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

/* Puts a moby into the world grid again at its present place. */
static __inline__ void UpdateLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveLink(link);
}

/* Feeds the charge in front of the moth. */
static __inline__ void UpdateCharge(Moby *self, MothraState *state)
{
    VEC3 pos;

    LocalToWorld(&pos, &self->matrix, &D_L18_0024CEE8);
    EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&state->charge, D_L18_0024CF88, state->chargeTime, &pos);
}

void OperaMothra_Update__FP4Mobyf(Moby *self, float dt)
{
    MothraParams *params = self->params;
    MothraState *state = self->state;
    float height;                       /* where the moth goes when it rises or comes down */

    if (self->mode == 0) {
        Moby *wing;

        state->leftWing = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(GenericTieForm_GetType__Fv(), 0x4B857C96, &self->matrix, 0xFF, 0);
        wing = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(GenericTieForm_GetType__Fv(), 0x4B857C96, &self->matrix, 0xFF, 0);
        state->rightWing = wing;
        Negate(&wing->matrix.row[0], &self->matrix.row[0]);
        Negate(&wing->matrix.row[1], &self->matrix.row[1]);
        self->time = 0.0f;
        self->mode = 1;
        HUDMOOTATOR_SetCaptionID__FUi(0x7C8);
        D_L18_00214454 = self;
    } else if (self->mode == 1) {
        if (D_L18_00214450 >= (float)params->butterfliesNeeded) {
            D_L18_00214450 = 0.0f;
            self->mode = 2;
            HUDMOOTATOR_Refresh__FfUcf(1.0f, 2, 0.0001f);
        } else {
            float charge = 0.00001f;

            if (charge < D_L18_00214450)
                charge = D_L18_00214450;
            charge /= (float)params->butterfliesNeeded;
            HUDMOOTATOR_Refresh__FfUcf(charge, 2, 0.0001f);
        }
    } else if (self->mode == 2) {
        self->time = 0.0f;
        self->mode = 3;
    } else if (self->mode == 4) {
        RefreshBossBar(state);
        OperaMothra_UpdateCamera__FP4Moby(self);
        OperaMothra_FacePlayer__FP4Moby(self);
        self->time += 1.0f / 25.0f;
        if (self->time >= 1.0f) {
            self->time = 0.0f;
            self->phase = 0;
            state->chargeTime = 0.0f;
            self->mode = 5;
        }
        OperaMothra_FlapWings__FP4Moby(self);
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1D, OperaMothra_DrawStrings__F10DRAW_LayerPv, self);
    } else if (self->mode == 5) {
        RefreshBossBar(state);
        OperaMothra_FacePlayer__FP4Moby(self);
        OperaMothra_UpdateCamera__FP4Moby(self);
        Advance(self, 1.0f / (1.5f * 25.0f));
        UpdateCharge(self, state);
        if (self->time >= 1.0f) {
            if (state->useMines)
                OperaMothra_StartMineLaser__FP4Moby(self);
            else
                OperaMothra_StartLaserSweep__FP4Moby(self);
            state->useMines = rand() & 1;
        }
        OperaMothra_FlapWings__FP4Moby(self);
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1D, OperaMothra_DrawStrings__F10DRAW_LayerPv, self);
    } else if (self->mode == 6) {
        OperaMothra_UpdateMineLaser__FP4Moby(self);
    } else if (self->mode == 7) {
        OperaMothra_UpdateLaserSweep__FP4Moby(self);
    } else if (self->mode == 8) {
        RefreshBossBar(state);
        OperaMothra_UpdateCamera__FP4Moby(self);
        if (self->phase == 0) {
            self->time += 1.0f / 25.0f;
            if (self->time >= 3.5f) {
                self->phase = 1;
                self->time = 0.0f;
            }
            if (state->swing < 0.0f || __builtin_fabsf(state->swing) < 0.5f * 3.14159265f)
                state->swingRate += 0.2f * (1.0f / 25.0f);
            else
                state->swingRate -= 0.2f * (1.0f / 25.0f);
            state->swingRate *= 0.93f;
            state->swing += state->swingRate;
            state->swing = WrapAngle(state->swing);
            {
                MATRIX3 rotation;
                Moby *wing;

                wing = state->leftWing;
                VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const VEC3 *)&self->matrix.row[2], state->swing);
                AddTo(POS(wing), (const VEC3 *)&wing->matrix.row[0], 5.0f);
                VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&wing->matrix, &self->matrix, &rotation);
                AddTo(POS(wing), (const VEC3 *)&wing->matrix.row[0], -5.0f);
                wing = state->rightWing;
                VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const VEC3 *)&self->matrix.row[2], 3.14159265f - state->swing);
                AddTo(POS(wing), (const VEC3 *)&wing->matrix.row[0], 5.0f);
                VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&wing->matrix, &self->matrix, &rotation);
                AddTo(POS(wing), (const VEC3 *)&wing->matrix.row[0], -5.0f);
            }
        } else if (self->phase == 1) {
            float before;
            float delta;

            if (!SOUND_IsHandleValid__FUi(state->sound))
                state->sound = PLAY_SOUND(D_L18_0034AFC0, POS(self));
            else
                SOUND_SetPosition__FUiPC4VEC3(state->sound, POS(self));
            Advance(self, 1.0f / 75.0f);
            before = self->matrix.row[3].y;
            height = Lerp(LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->matrix.row[3].y, 20.0f, self->time);
            self->matrix.row[3].y = height;
            delta = height - before;
            state->leftWing->matrix.row[3].y = state->rightWing->matrix.row[3].y += delta;
            if (self->time >= 1.0f) {
                D_L18_00214454 = 0;
                StopSound(&state->sound);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
        }
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1D, OperaMothra_DrawStrings__F10DRAW_LayerPv, self);
    } else if (self->mode == 3) {
        float start;

        if (!SOUND_IsHandleValid__FUi(state->sound))
            state->sound = PLAY_SOUND(D_L18_0034AFC0, POS(self));
        else
            SOUND_SetPosition__FUiPC4VEC3(state->sound, POS(self));
        Restart(&g_ob_help_timer);
        UpdateLink(&state->link, GetCollisionAttributes(self) | 0x1000);
        OperaMothra_FacePlayer__FP4Moby(self);
        Advance(self, 1.0f / (1.5f * 25.0f));
        start = 20.0f;
        height = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->matrix.row[3].y;
        self->matrix.row[3].y = Lerp(start, height, self->time);
        state->leftWing->matrix.row[3].y = state->rightWing->matrix.row[3].y = self->matrix.row[3].y;
        if (self->time >= 1.0f) {
            StopSound(&state->sound);
            PLAY_SOUND(D_L18_0034AFD8, POS(self));
            self->time = 0.0f;
            self->mode = 4;
        }
        HUDBOSSBAR_Refresh__FUiffUc(0x1775, 1.0f, 1.0f, 75);
    }

    if (self->mode != 8) {
        if ((self->flags & 8) && state->swing >= 0.9f) {
            FIRESMOKE_SphereEmitter smoke;
            SparkleEmitter sparkle;

            smoke.motion = D_L18_0024D028;
            smoke.config = D_L18_0024CFF0;
            CopyVec(&smoke.center, POS(self));
            smoke.radiusMin = 0.0f;
            smoke.radiusMax = 1.0f;
            FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(D_L18_00214448, &smoke, 20, 0.0f, 0.0f);
            sparkle.radius = D_L18_0024CEF8;
            CopyVec(&sparkle.center, &smoke.center);
            sparkle.config = D_L18_0024D048;
            Sparkle_Emit__FiPC14SparkleEmitteri(D_L18_0021444C, &sparkle, 100);
            PLAY_SOUND(D_L18_0034AFE8, POS(self));
            if (state->laserActive) {
                Line_Stop__FP10Line_Group(&state->charge.lines[0]);
                Line_Stop__FP10Line_Group(&state->charge.lines[1]);
            }
            state->swing = 0.0f;
            state->swingRate = 0.3f;
            self->time = 0.0f;
            self->mode = 8;
            self->phase = 0;
            self->flags |= 0x20;
            RemoveLink(&state->link);
        }
    }
    if (state->leftWing != 0)
        SetObjectMatrix(state->leftWing->object, &state->leftWing->matrix);
    if (state->rightWing != 0)
        SetObjectMatrix(state->rightWing->object, &state->rightWing->matrix);
}
