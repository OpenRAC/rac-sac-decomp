/* Begin__10GBP_Repair -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the bot to repair, starts the electric arcs from a point above this
 * bot to the antenna of the other, plays the repair sound and then begins like
 * the ground state.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 up;                    /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct Electric_Data Electric_Data;
typedef struct Electric_Config Electric_Config;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct RepairData {
    Moby *target;               /* 0x00 */
    Electric_Data *arcs[4];     /* 0x04 */
    int unk_14;
    VEC3 source;                /* 0x18 */
    char pad_24[0x10];
    int sound;                  /* 0x34 */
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

extern const VEC3 G_UpVector;
extern const Electric_Config D_L04_00289AD0;
extern const SOUND_ASSET_HANDLE D_L04_003CD910;

extern Moby *GadgetBot_GetBestRepairTarget__FP4Moby(Moby *moby);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern const VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *moby, int antenna);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(Electric_Data *data, const Electric_Config *config,
                                                                          const VEC3 *from, const VEC3 *to, const VEC3 *up);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch,
                                                                int b, float dist, unsigned char c, int d);
extern void Begin__12GBP_OnGround(State *self);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

void Begin__10GBP_Repair(State *self)
{
    Moby *moby = self->machine->moby;
    RepairData *data = self->machine->data;
    unsigned int i;

    data->target = GadgetBot_GetBestRepairTarget__FP4Moby(moby);
    data->unk_14 = 0;
    AddScaled(&data->source, &moby->pos, &moby->up, 0.55f);
    for (i = 0; i < 4; i++) {
        data->arcs[i] = Electric_GetPooledData__Fv();
        if (data->arcs[i] != 0) {
            const VEC3 *antenna = GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(data->target, 0);

            Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(data->arcs[i], &D_L04_00289AD0, &data->source,
                                                                          antenna, &G_UpVector);
        }
    }
    data->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L04_003CD910, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    Begin__12GBP_OnGround(self);
}
