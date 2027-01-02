/* Reflect__23ArenaReaperSpikeContentP4MobyPC4VEC3N22 -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns a reaper spike back along its reflected direction: a new parabola to a
 * point six units away is started and both ribbon trails are created again.
 * The result of the parabola set-up is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;


typedef struct ParabolaConfig {
    char data[0x4C];
} ParabolaConfig;

typedef struct RIBBON_LinearGroup {
    char data[0x1C];
} RIBBON_LinearGroup;

typedef struct SpikeState {
    char pad_00[0x10];
    ParabolaConfig parabola;        /* 0x10 */
    float time;                     /* 0x5C */
    char pad_60[0x8];
    RIBBON_LinearGroup sideRibbon;  /* 0x68 */
    RIBBON_LinearGroup upRibbon;    /* 0x84 */
} SpikeState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    SpikeState *state;              /* 0x58 */
} Moby;

struct RIBBON_LinearSettings;

extern int g_aReaperSpike_ribbonSys;
extern const struct RIBBON_LinearSettings D_L03_002950D8;

extern float sqrtf(float x);
extern void VEC_Reflect__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *v, const VEC3 *normal);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(ParabolaConfig *config, const VEC3 *start, const VEC3 *end, float speed, float gravity);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(RIBBON_LinearGroup *group, int system, const struct RIBBON_LinearSettings *settings);
extern void ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(RIBBON_LinearGroup *group, const VEC3 *pos, const VEC3 *axis);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / Length(v);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Reflect__23ArenaReaperSpikeContentP4MobyPC4VEC3N22(void *self, Moby *moby, const VEC3 *normal, const VEC3 *position, const VEC3 *direction)
{
    SpikeState *state = moby->state;
    VEC3 heading;
    VEC3 end;

    VEC_Reflect__FP4VEC3PC4VEC3T1(&heading, (VEC3 *)&moby->forward, normal);
    Normalize(&heading);
    AddScaled(&end, (VEC3 *)&moby->pos, &heading, 6.0f);
    MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(&state->parabola, (VEC3 *)&moby->pos, &end, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 8.0f, -4.8f);
    state->time = 7.5f * (1.0f / 25.0f);
    PAR_DestroyGroup__FP9PAR_Group(&state->sideRibbon);
    PAR_DestroyGroup__FP9PAR_Group(&state->upRibbon);
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(&state->sideRibbon, g_aReaperSpike_ribbonSys, &D_L03_002950D8);
    ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->sideRibbon, (VEC3 *)&moby->pos, (VEC3 *)&moby->right);
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(&state->upRibbon, g_aReaperSpike_ribbonSys, &D_L03_002950D8);
    ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->upRibbon, (VEC3 *)&moby->pos, (VEC3 *)&moby->up);
}
