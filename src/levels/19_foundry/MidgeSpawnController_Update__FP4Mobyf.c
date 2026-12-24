/* MidgeSpawnController_Update__FP4Mobyf -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the midge's settings once, then runs the alarms and spawns a midge at each interval
 * while enemies are queued. As in the retail code, the parameters are read again from the moby
 * before each loop over the alarms.
 */

typedef unsigned int u32;
typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct SpawnParams {
    MobyLink spawners[8];           /* 0x00 */
    MobyLink alarms[8];             /* 0x20 */
    float interval;                 /* 0x40 */
    MobyLink midge;                 /* 0x44 */
} SpawnParams;

typedef struct SpawnState {
    unsigned int spawnerCount;      /* 0x00 */
    unsigned int alarmCount;        /* 0x04 */
    unsigned int queued;            /* 0x08 */
    char midgeParams[0x80];         /* 0x0C */
    unsigned char alarmsOn;         /* 0x8C */
} SpawnState;

typedef struct MobyType {
    char pad_00[0x38];
    u32 paramsSize;                 /* 0x38 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    SpawnState *state;              /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

extern void *memcpy(void *dst, const void *src, u32 size);
extern void MidgeAlarm_StartAlarm__FP4Moby(Moby *alarm);
extern void MidgeAlarm_StopAlarm__FP4Moby(Moby *alarm);
extern void MidgeSpawnController_SpawnNextFromQueue__FP4Moby(Moby *self);

static __inline__ void StartAlarms(Moby *self, SpawnState *state)
{
    SpawnParams *params = self->params;
    unsigned int i;

    for (i = 0; i < state->alarmCount; i++) {
        MidgeAlarm_StartAlarm__FP4Moby(params->alarms[i].moby);
    }
    state->alarmsOn = 1;
}

static __inline__ void StopAlarms(Moby *self, SpawnState *state)
{
    SpawnParams *params = self->params;
    unsigned int i;

    for (i = 0; i < state->alarmCount; i++) {
        MidgeAlarm_StopAlarm__FP4Moby(params->alarms[i].moby);
    }
    state->alarmsOn = 0;
}

void MidgeSpawnController_Update__FP4Mobyf(Moby *self, float dt)
{
    SpawnParams *params = self->params;
    SpawnState *state = self->state;

    if (self->mode == 0) {
        Moby *midge = params->midge.moby;

        memcpy(state->midgeParams, midge->params, midge->type->paramsSize);
        self->mode = 1;
    }
    if (state->queued != 0) {
        if (!state->alarmsOn) {
            StartAlarms(self, state);
        }
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            MidgeSpawnController_SpawnNextFromQueue__FP4Moby(self);
            self->timer = params->interval;
        }
    } else if (state->alarmsOn) {
        StopAlarms(self, state);
        self->timer = 2.0f;
    }
}
