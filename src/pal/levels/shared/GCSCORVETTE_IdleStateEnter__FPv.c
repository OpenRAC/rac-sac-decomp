/* GCSCORVETTE_IdleStateEnter__FPv -- 468 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the corvette's idle state: blends the hover motor, selects the wave preset and either opens the launcher or sets the inactive turret state.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_107C20.c.
 */

typedef struct {
    int handler;
    char pad04[0x54];
} RingSlot;

typedef struct {
    RingSlot slots[3];
    unsigned int head;
    unsigned int count;
} Queue;

typedef struct {
    char pad00[0x3C];
    float inactiveStart;
    float inactiveEnd;
    int preset;
    int count;
    float delay;
    char pad50[4];
    unsigned char wrap;
    char pad55[3];
    float activeStart;
    float activeEnd;
    char pad60[0x60];
    char transition[1];
} Config;

typedef struct {
    char pad00[0xC];
    unsigned char active;
    char pad0D[3];
    float delay;
    int count;
    char pad18[0x114];
    Queue queue;
    char pad23C[0x1F4];
    Config *config;
    char pad434[0x198];
    int pending;
} LaunchState;

typedef struct {
    char pad00[0x9C];
} LaunchPreset;

typedef struct {
    int index;
    char pad04[8];
} PresetLookup;

typedef struct {
    char pad00[0x4103C];
    PresetLookup lookup[1024];
} PresetRegistry;

extern LaunchPreset g_gcs_waveDefaults[];
extern LaunchPreset D_L24_00378EB0[];
extern PresetRegistry g_gcs;

extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(Queue *, int, float);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *, char *);
extern void GCSCORVETTE_IdleStopBreather__FP17GCSCORVETTE_Actor(LaunchState *);
extern void GCSCORVETTE_OpenLauncher__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfigiibi(LaunchState *, int, LaunchPreset *, int, int, int, int);
extern void GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(char *, int, float, float);

static __inline__ unsigned char IsNewest(Queue *queue, int handler)
{
    if (queue->count == 0)
        return 0;
    return queue->slots[(queue->head + queue->count - 1) % 3].handler == handler;
}

void GCSCORVETTE_IdleStateEnter__FPv(LaunchState *state)
{
    Config *config = state->config;
    LaunchPreset *preset;
    int index;

    if (!IsNewest(&state->queue, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf))
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&state->queue, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)),
                    config->transition);
    state->pending = 0;

    index = config->preset;
    if (index < 0)
        preset = 0;
    else if (index < 11)
        preset = &g_gcs_waveDefaults[index];
    else {
        index -= 11;
        if (g_gcs.lookup[index].index == -1)
            preset = 0;
        else
            preset = &D_L24_00378EB0[index];
    }

    state->delay = preset ? config->delay : 1.0e30f;
    GCSCORVETTE_IdleStopBreather__FP17GCSCORVETTE_Actor(state);
    if (state->delay <= 0.0f) {
        state->count = 0;
        state->active = 1;
        GCSCORVETTE_OpenLauncher__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfigiibi(state, 0, preset, 0, config->count, config->wrap, 1);
        state->count += config->count;
        GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff((char *)state, 3, config->activeStart, config->activeEnd);
    } else {
        state->active = 0;
        GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff((char *)state, 0xFC, config->inactiveStart, config->inactiveEnd);
    }
}
