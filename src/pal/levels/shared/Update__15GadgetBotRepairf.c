/* Update__15GadgetBotRepairf -- 828 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a repair: walks to the target, turns to it, heals it through the
 * electric arcs and ends once they have faded.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Electric_Data Electric_Data;
typedef struct Moby Moby;

/* Working data of the repair state. */
typedef struct RepairData {
    Moby *target;                   /* 0x00 */
    Electric_Data *arcs[4];         /* 0x04 */
    float time;                     /* 0x14 */
    VEC3 arcStart;                  /* 0x18 */
    float moveSpeed;                /* 0x24 */
    VEC3 lastPos;                   /* 0x28 */
    char pad_34[4];
    unsigned char phase;            /* 0x38 */
} RepairData;

typedef struct GadgetBotContext {
    char pad_00[0xC];
    RepairData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

typedef struct GadgetBotRepair {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
} GadgetBotRepair;

typedef struct Electric_Config {
    char pad_00[0x14];
    float duration;                 /* 0x14 */
} Electric_Config;

struct Electric_Data {
    char pad_00[0x20];
    const Electric_Config *config;  /* 0x20 */
    float time;                     /* 0x24 */
    char pad_28[8];
    signed char phase;              /* 0x30 */
};

typedef struct GadgetBotState {
    char pad_000[0x204];
    int request;                    /* 0x204 */
    char pad_208[8];
    float health;                   /* 0x210 */
} GadgetBotState;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} Navigate;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
    GadgetBotState *state;          /* 0x58 */
};

typedef struct SpringParams SpringParams;

extern const SpringParams D_L04_002CCCF4;
extern const Electric_Config D_L04_00289AD0;
extern const VEC3 G_UpVector;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3(Moby *moby, float *speed, VEC3 *lastPos);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle,
                                                                      const VEC3 *target, const SpringParams *spring);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern const VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *moby, int antenna);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
    Electric_Data *data, const Electric_Config *config, const VEC3 *start, const VEC3 *end, const VEC3 *up);
extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern float GadgetBot_GetMaxHp__Fv(void);
extern float fabsf(float x);

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void UpdateArcs(Electric_Data **arcs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (arcs[i] != 0)
            Electric_Update__FP13Electric_Data(arcs[i]);
    }
}

static __inline__ int IsInPhase(const Electric_Data *data, int phase)
{
    return data->phase == phase;
}

void Update__15GadgetBotRepairf(GadgetBotRepair *self, float dt)
{
    RepairData *data = self->context->data;
    Moby *moby = self->context->moby;
    Navigate *navigate = moby->navigate;
    GadgetBotState *state = moby->state;

    if (data->phase == 0) {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &data->target->pos, 0);
        GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3(moby, &data->moveSpeed, &data->lastPos);
        if (FlatDistanceSquared(&data->target->pos, &moby->pos) <= 1.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
            data->phase = 1;
        } else {
            data->time += 1.0f / 25.0f;
            if (data->time >= 3.0f)
                moby->state->request = 0;
        }
    } else if (data->phase == 1) {
        if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
                moby, &navigate->turnSpeed, &navigate->turnAngle, &data->target->pos, &D_L04_002CCCF4) >= 0.98f) {
            unsigned int i;

            for (i = 0; i < 4; i++) {
                data->arcs[i] = Electric_GetPooledData__Fv();
                if (data->arcs[i] != 0)
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                        data->arcs[i], &D_L04_00289AD0, &data->arcStart,
                        GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(data->target, 0), &G_UpVector);
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 17, 0.125f, 0, 1, 0.0f);
            data->phase = 2;
        }
    } else if (data->phase == 2) {
        GadgetBotState *target;
        float maxHealth;

        UpdateArcs(data->arcs);
        target = data->target->state;
        target->health += GadgetBot_GetMaxHp__Fv() * (1.0f / 50.0f);
        maxHealth = GadgetBot_GetMaxHp__Fv();
        if (target->health > maxHealth)
            target->health = maxHealth;
        if (target->health >= GadgetBot_GetMaxHp__Fv()) {
            unsigned int i;

            for (i = 0; i < 4; i++) {
                if (data->arcs[i] != 0)
                    data->arcs[i]->time = fabsf(data->arcs[i]->config->duration) + 1.0f;
            }
        }
        if (data->arcs[0] == 0 || IsInPhase(data->arcs[0], 2))
            data->phase = 3;
    } else if (data->phase == 3) {
        UpdateArcs(data->arcs);
        if (data->arcs[0] == 0 || IsInPhase(data->arcs[0], 3))
            state->request = 0;
    }
}
