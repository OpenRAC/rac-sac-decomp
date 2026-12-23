/* ZillaBot_UpdateElectricity__FbN30PbT4 -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates, starts, fades or stops the electric arcs between the giant robot and the
 * capacitors that still stand, and reports when all of them are in the asked state.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct Electric_Config {
    char pad_00[0x14];
    float duration;                 /* 0x14 */
} Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x20];
    const Electric_Config *config;  /* 0x20 */
    float time;                     /* 0x24 */
    char pad_28[8];
    signed char status;             /* 0x30 */
} Electric_Data;

typedef struct ZillaBotParams {
    char pad_00[0x20];
    Moby *capacitors[3];            /* 0x20 */
} ZillaBotParams;

typedef struct ZillaBotState {
    char pad_00[0x48];
    Electric_Data *electric[3][3];  /* 0x48 */
    char pad_6C[0x68];
    VEC3 electricStart[3];          /* 0xD4 */
    VEC3 electricEnd[3];            /* 0xF8 */
} ZillaBotState;

extern Moby *D_L05_00203554;
extern const Electric_Config D_L05_00203590;
extern const VEC3 G_UpVector;

extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
    Electric_Data *data, const Electric_Config *config, const VEC3 *start, const VEC3 *end,
    const VEC3 *up);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);

static __inline__ Moby **At(Moby **mobys, int index)
{
    return &mobys[index];
}

void ZillaBot_UpdateElectricity__FbN30PbT4(int update, int start, int fade, int stop,
                                           unsigned char *allStopped, unsigned char *allRunning)
{
    ZillaBotState *state = D_L05_00203554->state;
    Moby **capacitors = ((ZillaBotParams *)D_L05_00203554->params)->capacitors;
    int numStopped = 0;
    int numRunning = 0;
    int count = 0;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 3; i++) {
        if ((*At(capacitors, i))->mode != 2) {
            for (j = 0; j < 3; j++) {
                Electric_Data *data = state->electric[i][j];

                count++;
                if (update)
                    Electric_Update__FP13Electric_Data(data);
                if (start)
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                        data, &D_L05_00203590, &state->electricStart[i], &state->electricEnd[i],
                        &G_UpVector);
                if (fade)
                    data->time = __builtin_fabsf(data->config->duration) + 1.0f;
                if (stop)
                    Electric_Stop__FP13Electric_Data(data);
                if (allStopped && data->status == 3)
                    numStopped++;
                if (allRunning && data->status == 1)
                    numRunning++;
            }
        }
    }

    if (allStopped && numStopped == count)
        *allStopped = 1;
    else if (allRunning && numRunning == count)
        *allRunning = 1;
}
