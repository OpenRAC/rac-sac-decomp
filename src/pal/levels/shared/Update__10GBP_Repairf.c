/* Update__10GBP_Repairf -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the electric arcs and heals the target bot over time. The arcs fade
 * out when the target is fully repaired or too far away, and once they have
 * ended they are freed and the repair is over. The ground state's update follows.
 */

typedef struct GadgetBot {
    char pad_000[0x204];
    int repairRequest;          /* 0x204 */
    char pad_208[8];
    float hp;                   /* 0x210 */
} GadgetBot;

typedef struct Moby {
    char pad_00[0x30];
    float x;                    /* 0x30 */
    float y;                    /* 0x34 */
    float z;                    /* 0x38 */
    char pad_3C[0x1C];
    GadgetBot *bot;             /* 0x58 */
} Moby;

typedef struct Electric_Config {
    char pad_00[0x14];
    float fadeTime;             /* 0x14 */
} Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x20];
    const Electric_Config *config; /* 0x20 */
    float time;                 /* 0x24 */
    char pad_28[8];
    signed char state;          /* 0x30 */
} Electric_Data;

typedef struct RepairData {
    Moby *target;               /* 0x00 */
    Electric_Data *arcs[4];     /* 0x04 */
} RepairData;

typedef struct StateMachine {
    char pad_00[0xC];
    RepairData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(Electric_Data *data);
extern float GadgetBot_GetMaxHp__Fv(void);
extern void Update__12GBP_OnGroundf(State *self, float dt);

static __inline__ int IsInState(const Electric_Data *data, int state)
{
    return data->state == state;
}

static __inline__ float DistanceSqXZ(const Moby *a, const Moby *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Update__10GBP_Repairf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    RepairData *data = self->machine->data;
    GadgetBot *bot = moby->bot;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (data->arcs[i] != 0)
            Electric_Update__FP13Electric_Data(data->arcs[i]);
    }
    if (data->arcs[0] == 0 || IsInState(data->arcs[0], 3)) {
        unsigned int i;

        for (i = 0; i < 4; i++) {
            if (data->arcs[i] != 0) {
                Electric_Stop__FP13Electric_Data(data->arcs[i]);
                Electric_FreePooledData__FP13Electric_Data(data->arcs[i]);
                data->arcs[i] = 0;
            }
        }
        bot->repairRequest = 0;
    } else if (!IsInState(data->arcs[0], 2)) {
        GadgetBot *target = data->target->bot;
        float maxHp;

        target->hp += GadgetBot_GetMaxHp__Fv() * (1.0f / 50.0f);
        maxHp = GadgetBot_GetMaxHp__Fv();
        if (target->hp > maxHp)
            target->hp = maxHp;
        if (target->hp >= GadgetBot_GetMaxHp__Fv() || DistanceSqXZ(data->target, moby) >= 36.0f) {
            unsigned int i;

            for (i = 0; i < 4; i++) {
                if (data->arcs[i] != 0)
                    data->arcs[i]->time = __builtin_fabsf(data->arcs[i]->config->fadeTime) + 1.0f;
            }
        }
    }
    Update__12GBP_OnGroundf(self, dt);
}
