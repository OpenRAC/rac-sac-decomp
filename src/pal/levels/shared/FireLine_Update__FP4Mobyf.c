/* FireLine_Update__FP4Mobyf -- 1488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a line of fire on the ground: ends it when its time is over, emits its fire, its smoke and 15
 * flames at random places along the line, and sets on fire the creatures that touch it.
 *
 * The vector `unused` is never read or written; the retail frame has the place for it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { float m[12]; } MATRIX43;
typedef struct PLAYER PLAYER;

typedef struct FireLine {
    float starts[3];                /* 0x00 */
    VEC3 boundsMax;                 /* 0x0C */
    VEC3 boundsMin;                 /* 0x18 */
    MATRIX43 inverse;               /* 0x24 */
    int sound;                      /* 0x54 */
    int kind;                       /* 0x58 */
} FireLine;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    FireLine *line;                 /* 0x58 */
    char pad_5C[0x14];
    float lifeTime;                 /* 0x70 */
} Moby;

typedef struct GridEntry {
    char pad_00[4];
    Moby *moby;                     /* 0x04 */
} GridEntry;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;

typedef struct DamageInfo {
    int unk_00;
    float damage;                   /* 0x04 */
    int unk_08;
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct FireEmitter {
    const void *config;             /* 0x00 */
    const MATRIX43 *volume;         /* 0x04 */
    const VEC3 *velocity;           /* 0x08 */
} FireEmitter;

typedef struct FlameEmitter {
    const void *config;             /* 0x00 */
    const VEC3 *position;           /* 0x04 */
    const VEC3 *right;              /* 0x08 */
    const VEC3 *forward;            /* 0x0C */
} FlameEmitter;

extern PLAYER *g_pActivePlayer;
extern GridEntry **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];
extern DamageInfo g_weaponstats_damageInfo[];
extern const VEC3 D_L03_002D6F70;
extern const char D_L03_002D6F80[];
extern const float D_L03_002D6FB8[];
extern const void *D_L03_00295960[];
extern const void *D_L03_00295A40[];
extern int D_L03_002957E0[];
extern int D_L03_00295A60[];
extern int D_L03_00295788;
extern int D_L03_0029578C;
extern const char D_L03_00295790[];
extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const void *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern const void *PlasmaWhipShared_GetMobyFlameEffect__Fi(int kind);

extern void GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
    int system, const void *config, const MATRIX43 *volume, const VEC3 *velocity, int count, float first, float step);

extern void GENPAR_FireLineSmokeEmit__FiPC26GENPAR_FireLineSmokeConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
    int system, const void *config, const MATRIX43 *volume, const VEC3 *velocity, int count, float first, float step);

extern void GENPAR_FireBaseEmit__FiPC21GENPAR_FireBaseConfigPC18GENPAR_PointVolumePC4VEC3T3iff(
    int system, const void *config, const VEC3 *position, const VEC3 *right, const VEC3 *forward, int count, float first, float step);

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    GridEntry **results, WorldGrid *grid, const VEC3 *min, const VEC3 *max, int typeFlags, int flags);

extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *target, const void *config, float damage, unsigned int gadget, PLAYER *player,
    int strength, int flag, const void *effect, const VEC3 *pos);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return RandomUnit() * range + low;
}

/* Emits the particles due in this frame; the part of a particle that is left waits for the next frame. */
static __inline__ void EmitFire(int system, const FireEmitter *emitter, float *start, float rate, float step, float minimum)
{
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
            system, emitter->config, emitter->volume, emitter->velocity, (int) count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

static __inline__ void EmitSmoke(int system, const FireEmitter *emitter, float *start, float rate, float step, float minimum)
{
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        GENPAR_FireLineSmokeEmit__FiPC26GENPAR_FireLineSmokeConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
            system, emitter->config, emitter->volume, emitter->velocity, (int) count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

static __inline__ void EmitFlame(int system, const FlameEmitter *emitter)
{
    GENPAR_FireBaseEmit__FiPC21GENPAR_FireBaseConfigPC18GENPAR_PointVolumePC4VEC3T3iff(
        system, emitter->config, emitter->position, emitter->right, emitter->forward, 1, 0.0f, 0.0f);
}

/* Finds the objects of both grids in a box; returns their number. */
static __inline__ int QueryGrids(const VEC3 *min, const VEC3 *max)
{
    GridEntry **out = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, grid, min, max, 0x69, 1);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out - g_dynaGridResults;
}

static __inline__ int IsIgnored(unsigned int category)
{
    return !((0xAE3E >> category) & 1);
}

/* One past the end of the unit length, zero otherwise. The retail code also takes the absolute value of
   this result, which is never negative, so that changes nothing. */
static __inline__ float Outside(float x)
{
    float excess = 0.0f;

    if (x > 1.0f)
        excess = 1.0f;
    return excess;
}

void FireLine_Update__FP4Mobyf(Moby *moby, float step)
{
    FireLine *line;
    FireEmitter fire;
    MATRIX43 volume;
    FireEmitter smoke;
    FlameEmitter flame;
    VEC3 right;
    VEC3 forward;
    VEC3 position;
    VEC3 unused;
    VEC3 local;
    GridEntry **entry;
    GridEntry **end;
    float rate;
    float period;
    int system;
    int count;
    int i;

    moby->lifeTime -= 1.0f;
    if (moby->lifeTime <= 0.0f) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(moby, 1);
        return;
    }
    line = moby->line;
    fire.velocity = &D_L03_002D6F70;
    fire.volume = &volume;
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&volume, moby);
    fire.config = D_L03_00295960[line->kind];
    rate = D_L03_002D6FB8[line->kind];
    system = D_L03_002957E0[line->kind];
    if (rate != 0.0f)
        period = 1.0f / rate;
    else
        period = 0.0f;
    EmitFire(system, &fire, &line->starts[0], rate, period, 0.0f);
    if (line->kind == 0)
        EmitFire(D_L03_00295788, &fire, &line->starts[1], 750.0f * (1.0f / 25.0f), 1.0f / (750.0f * (1.0f / 25.0f)), 0.0f);
    smoke.volume = &volume;
    smoke.config = D_L03_00295790;
    smoke.velocity = &D_L03_002D6F70;
    EmitSmoke(D_L03_0029578C, &smoke, &line->starts[2], 250.0f * (1.0f / 25.0f), 1.0f / (250.0f * (1.0f / 25.0f)), 0.0f);
    flame.config = D_L03_00295A40[line->kind];
    flame.position = &position;
    flame.right = &right;
    flame.forward = &forward;
    right.y = 0.0f;
    forward.y = 0.0f;
    for (i = 0; i < 15; i++) {
        float angle;

        AddScaled(&position, &moby->pos, &moby->right, RandomRange(-0.9f, 0.9f));
        position.y += 0.1f;
        angle = RandomUnit() * 2.0f * 3.1415927f;
        right.x = cosf(angle);
        right.z = sinf(angle);
        forward.x = -right.z;
        forward.z = right.x;
        EmitFlame(D_L03_00295A60[line->kind], &flame);
    }
    count = QueryGrids(&line->boundsMin, &line->boundsMax);
    entry = g_dynaGridResults;
    end = entry + count;
    for (; entry != end; entry++) {
        Moby *target = (*entry)->moby;

        if (IsIgnored(target->type->category))
            continue;
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&local, &line->inverse, &target->pos);
        if (__builtin_fabsf(Outside(local.x)) == 0.0f && __builtin_fabsf(Outside(local.z)) == 0.0f
            && local.y >= 0.5f && local.y <= 2.0f) {
            int weapon = GADGET_GetCurrentPowerLevel__FUi(7) + 0xA1;
            PLAYER *player = g_pActivePlayer;
            const void *effect = PlasmaWhipShared_GetMobyFlameEffect__Fi(line->kind);
            const DamageInfo *info = &g_weaponstats_damageInfo[weapon];

            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                target, D_L03_002D6F80, info->damage, 7, player, info->strength, 1, effect, 0);
        }
    }
}
