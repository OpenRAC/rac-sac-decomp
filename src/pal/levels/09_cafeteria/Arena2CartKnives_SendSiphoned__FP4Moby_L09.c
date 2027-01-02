/* Arena2CartKnives_SendSiphoned__FP4Moby -- 464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the knives be sucked straight up: starts a parabola without gravity along the up
 * vector, picks a random value and starts the ribbon behind them. The last call evaluates
 * the parabola at time zero and its result is not used, nor is the one of the call that
 * prepares the parabola.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyType MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct ParabolaConfig {
    char pad_00[0x34];
    VEC3 velocity;                  /* 0x34 */
    char pad_40[0xC];
} ParabolaConfig;

typedef struct RibbonGroup {
    int unk_00;
} RibbonGroup;

typedef struct KnivesState {
    float scale;                    /* 0x00 */
    float unk_04;
    int unk_08;
    ParabolaConfig path;            /* 0x0C */
    RibbonGroup ribbon;             /* 0x58 */
} KnivesState;

struct RibbonSettings;

extern const VEC3 G_UpVector;
typedef struct RibbonSystem {
    int id;                         /* 0x00 */
} RibbonSystem;

extern RibbonSystem g_arena2CartKnife_ribbonSys;
extern const struct RibbonSettings D_L09_00292B88;
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    RibbonGroup *group, int system, const struct RibbonSettings *settings);
extern void Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
    RibbonGroup *group, const VEC3 *start, const VEC3 *end);
extern int MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(
    ParabolaConfig *config, const VEC3 *origin, const VEC3 *velocity, float gravity);
extern const VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(ParabolaConfig *config, float time);
extern int rand(void);
extern float sqrtf(float x);

/* The first three components of a four-component vector. */
static __inline__ const VEC3 *Xyz(const VEC4 *v)
{
    return (const VEC3 *)v;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.65661287e-10f * range + low;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float s = length / Length(v);

    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SetMode(Moby *moby, int mode)
{
    moby->mode = mode;
}

void Arena2CartKnives_SendSiphoned__FP4Moby(Moby *self)
{
    KnivesState *state = self->state;
    VEC3 velocity;
    VEC3 tip;

    SetLength(&velocity, &G_UpVector, 11.0f);
    MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(
        &state->path, Xyz(&self->matrix.pos), &velocity, 0.0f);
    SetMode(self, 4);
    self->timer = 0.0f;
    state->unk_04 = RandomRange(0.2f, 0.35f);
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
        &state->ribbon, g_arena2CartKnife_ribbonSys.id, &D_L09_00292B88);
    AddScaled(&tip, Xyz(&self->matrix.pos), Xyz(&self->matrix.forward), 0.15f);
    Arena2CartKnives_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
        &state->ribbon, &tip, Xyz(&self->matrix.forward));
    MU_Parabola__FP17MU_ParabolaConfigf(&state->path, 0.0f);
}
