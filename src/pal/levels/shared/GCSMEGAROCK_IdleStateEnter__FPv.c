/* GCSMEGAROCK_IdleStateEnter__FPv -- 432 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enter handler of the idle state: sets the four turret timers, blends in the hover motor
 * unless it is already the newest one, and picks the delays before the next wave and turn.
 */

typedef struct Motor {
    int update;                 /* 0x00 */
    char pad_04[0x54];
} Motor;

typedef struct MotorQueue {
    Motor motor[3];             /* 0x000 */
    unsigned int head;          /* 0x108 */
    unsigned int count;         /* 0x10C */
} MotorQueue;

typedef struct TurretConfig {
    float unk_00;
    float delay;                /* 0x04 */
    float unk_08;
} TurretConfig;

typedef struct Config {
    char pad_000[0xCC];
    float turretDelay;          /* 0x0CC */
    float unk_0D0;
    int wave;                   /* 0x0D4 */
    int unk_0D8;
    float waveDelay;            /* 0x0DC */
    char pad_0E0[8];
    TurretConfig turret[4];     /* 0x0E8 */
    char hover[1];              /* 0x118 */
} Config;

typedef struct Actor {
    char pad_000[0xC];
    float turretTimer[4];       /* 0x00C */
    float waveTimer;            /* 0x01C */
    float turnTimer;            /* 0x020 */
    char pad_024[4];
    unsigned char launching;    /* 0x028 */
    char pad_029[0x23F];
    MotorQueue motors;          /* 0x268 */
    char pad_378[0x22C];
    Config *config;             /* 0x5A4 */
    char pad_5A8[0x3C4];
    float unk_96C;              /* 0x96C */
} Actor;

typedef struct WaveConfig {
    char pad_00[0x9C];
} WaveConfig;

typedef struct WaveEntry {
    int index;                  /* 0x00 */
    char pad_04[8];
} WaveEntry;

typedef struct GameState {
    char pad_00000[0x4103C];
    WaveEntry wave[1024];         /* 0x4103C */
} GameState;

extern WaveConfig g_gcs_waveDefaults[];
extern WaveConfig D_L24_00378EB0[];
extern GameState g_gcs;

extern int rand(void);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *entry, float scale);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
    MotorQueue *queue, int update, float blendTime);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
    char *data, char *config);

static __inline__ unsigned char IsNewest(MotorQueue *queue, int update)
{
    if (queue->count == 0)
        return 0;
    return queue->motor[(queue->head + queue->count - 1) % 3].update == update;
}

static __inline__ float RandomUpTo(float limit)
{
    return (float)rand() * 4.656612873077392578125e-10f * limit;
}

static __inline__ float RandomBetween(float low, float high)
{
    return RandomUpTo(high - low) + low;
}

void GCSMEGAROCK_IdleStateEnter__FPv(void *object)
{
    Actor *actor = object;
    Config *config = actor->config;
    WaveConfig *wave;
    int index;
    int i;
    float delay = config->turretDelay;

    for (i = 0; i < 4; i++)
        actor->turretTimer[i] = delay + config->turret[i].delay;

    if (!IsNewest(&actor->motors, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf))
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                &actor->motors, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)),
            config->hover);

    index = config->wave;
    if (index < 0)
        wave = 0;
    else if (index < 11)
        wave = &g_gcs_waveDefaults[index];
    else {
        index -= 11;
        if (g_gcs.wave[index].index == -1)
            wave = 0;
        else
            wave = &D_L24_00378EB0[index];
    }

    actor->waveTimer = wave ? config->waveDelay : 1.0e30f;
    actor->launching = 0;
    actor->unk_96C = 0.0f;
    actor->turnTimer = RandomBetween(12.0f, 25.0f);
}
