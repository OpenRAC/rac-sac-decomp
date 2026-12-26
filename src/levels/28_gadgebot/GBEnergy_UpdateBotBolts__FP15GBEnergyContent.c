/* GBEnergy_UpdateBotBolts__FP15GBEnergyContent -- 1168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the electric bolts between the three gadget bots. Every bot is joined
 * to the next one by three bolts. One pair is checked per call, in turn: its
 * bolts are asked to start when the antennas are less than 7 apart on the
 * ground and nothing stands between them, and to stop when that is no longer
 * so. Then the bolts and the sound of every pair are started, updated or
 * stopped after the state of the pair. The distance and the surface that the
 * ray test fills in are not read.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct Moby Moby;

typedef struct CollSurfaceInfo {
    VEC3 pos;                               /* 0x00 */
    int surface;                            /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct Electric_Config {
    char pad_00[0x14];
    float delay;                            /* 0x14 */
} Electric_Config;

typedef enum Electric_State { ELECTRIC_RUNNING = 1, ELECTRIC_DONE = 3 } Electric_State;

typedef struct Electric_Data {
    char pad_00[0x20];
    Electric_Config *config;                /* 0x20 */
    float timer;                            /* 0x24 */
    char pad_28[8];
    signed char state;                      /* 0x30 */
    char pad_31[0xB];
} Electric_Data;

typedef enum PairPhase { PAIR_OFF = 0, PAIR_START = 1, PAIR_STOP = 2, PAIR_ON = 3 } PairPhase;

typedef struct GBEnergyContent {
    Moby *bots[3];                          /* 0x000 */
    Electric_Data bolts[3][3];              /* 0x00C */
    char pad_228[0x24];
    unsigned int sounds[3];                 /* 0x24C */
    unsigned char phases[3];                /* 0x258 */
    unsigned char check;                    /* 0x25B: the pair to check next */
} GBEnergyContent;

extern const Electric_Config D_L28_00204E50;
extern const SOUND_ASSET_HANDLE D_L28_00338DA8;
extern const VEC3 G_UpVector;
extern unsigned int G_invalidSoundHandle;
extern float sqrtf(float x);
extern const VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *moby, int antenna);

extern int MOBYCOLL_CollideRayWithWorld__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi(unsigned int group, float *distance,
    CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *dir, float length, int a, int b, int flags, unsigned int mask);

extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(Electric_Data *data,
    const Electric_Config *config, const VEC3 *start, const VEC3 *end, const VEC3 *up);

extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float b, unsigned char number, int flag);

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void Subtract(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

/* Makes v a unit vector and returns the length it had, or 0 when it is almost zero. */
static __inline__ float Normalize(VEC3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (length2 < 9.5367431640625e-7f)
        return 0.0f;
    length = sqrtf(length2);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

/* The square of the distance between two points on the ground. */
static __inline__ float GroundDistance2(const float *a, const float *b)
{
    float dx = a[0] - b[0];
    float dz = a[2] - b[2];

    return dx * dx + dz * dz;
}

/* Returns 1 when the points are too far apart or when something stands between them. */
static __inline__ int IsBlocked(const VEC3 *start, const VEC3 *end)
{
    CollSurfaceInfo info;
    VEC3 dir;
    float distance;
    float length;

    if (GroundDistance2(&end->x, &start->x) >= 49.0f)
        return 1;
    distance = 0.0f;
    Subtract(&dir.x, &end->x, &start->x);
    length = Normalize(&dir);
    if (MOBYCOLL_CollideRayWithWorld__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi(~4, &distance, &info, start, &dir,
            length, 0x28, 0, 0, 0))
        return 1;
    return 0;
}

static __inline__ unsigned char Electric_IsInState(const Electric_Data *data, int state)
{
    return data->state == state;
}

/* Lets the time that a running bolt waits before it fades run out now. */
static __inline__ void Electric_Expire(Electric_Data *data)
{
    data->timer = __builtin_fabsf(data->config->delay) + 1.0f;
}

static __inline__ void StartBolts(GBEnergyContent *self, unsigned int pair, const VEC3 *start, const VEC3 *end)
{
    unsigned int i;

    for (i = 0; i < 3; i++)
        Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(&self->bolts[pair][i], &D_L28_00204E50, start, end, &G_UpVector);
}

static __inline__ void UpdateBolts(GBEnergyContent *self, unsigned int pair)
{
    unsigned int i;

    for (i = 0; i < 3; i++)
        Electric_Update__FP13Electric_Data(&self->bolts[pair][i]);
}

/* Updates the bolts and makes those that are running end. */
static __inline__ void ExpireBolts(GBEnergyContent *self, unsigned int pair)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (Electric_IsInState(&self->bolts[pair][i], ELECTRIC_RUNNING))
            Electric_Expire(&self->bolts[pair][i]);
        Electric_Update__FP13Electric_Data(&self->bolts[pair][i]);
    }
}

static __inline__ void StopBolts(GBEnergyContent *self, unsigned int pair)
{
    unsigned int i;

    for (i = 0; i < 3; i++)
        Electric_Stop__FP13Electric_Data(&self->bolts[pair][i]);
}

void GBEnergy_UpdateBotBolts__FP15GBEnergyContent(GBEnergyContent *self)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        const VEC3 *start = GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(self->bots[i], 0);
        const VEC3 *end = GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(i + 1 >= 3 ? self->bots[0] : self->bots[i + 1], 0);

        if (self->check == i) {
            if (IsBlocked(start, end)) {
                int phase = self->phases[i];

                if (phase == PAIR_ON) {
                    phase = PAIR_STOP;
                    self->phases[i] = phase;
                }
            } else {
                int phase = self->phases[i];

                if (phase == PAIR_OFF) {
                    phase = PAIR_START;
                    self->phases[i] = phase;
                }
            }
        }

        if (self->phases[i] == PAIR_START) {
            StartBolts(self, i, start, end);
            self->sounds[i] = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->bots[i], &D_L28_00338DA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->phases[i] = PAIR_ON;
        }

        if (self->phases[i] == PAIR_ON) {
            UpdateBolts(self, i);
        } else if (self->phases[i] == PAIR_STOP) {
            if (SOUND_IsHandleValid__FUi(self->sounds[i])) {
                SOUND_StopPositionalSound__FUib(self->sounds[i], 0);
                self->sounds[i] = G_invalidSoundHandle;
            }
            ExpireBolts(self, i);
            if (Electric_IsInState(&self->bolts[i][0], ELECTRIC_DONE)) {
                StopBolts(self, i);
                self->phases[i] = PAIR_OFF;
            }
        }
    }

    self->check++;
    if (self->check >= 3)
        self->check = 0;
}
