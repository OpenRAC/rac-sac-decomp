/* Update__10Hypnotizedf -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the hypnotized state: turns the effect while the controlling object keeps
 * its hold, then plays the wake-up animation and marks the state as finished.
 */

typedef struct HypnotizedConfig {
    unsigned int anim_00;           /* 0x00 */
    char pad_04[0xC];
    int anim_10;                    /* 0x10 */
} HypnotizedConfig;

typedef struct HypnotizedData {
    int field_00;                   /* 0x00 */
    unsigned int phase;             /* 0x04 */
    float angle;                    /* 0x08 */
} HypnotizedData;

typedef struct StateMachine {
    struct State *first;            /* 0x00 */
    struct State *current;          /* 0x04 */
    struct State *previous;         /* 0x08 */
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct Hypnotized {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    const HypnotizedConfig *config; /* 0x0C */
    void *alert;                    /* 0x10 */
    Moby *source;                   /* 0x14 */
} Hypnotized;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

static __inline__ void Wrap(float *value, const float *min, const float *max)
{
    if (*value < *min)
        *value = *max - (*min - *value);
    else if (*value > *max)
        *value = *value - *max + *min;
}

void Update__10Hypnotizedf(Hypnotized *self, float dt)
{
    HypnotizedData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    switch (data->phase) {
    case 0:
        data->angle += 0.09f;
        {
            float min = 0.0f;
            float max = 1.0f;

            Wrap(&data->angle, &min, &max);
        }
        if ((self->source->flags & 0xF) != 1 || self->source->mode == 0)
            data->phase = 1;
        break;
    case 1:
        if (self->config->anim_10 != -1) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim_10, 0.05f, 0, 1, 0.0f);
            data->phase = 2;
        } else {
            data->phase = 3;
        }
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            data->phase = 3;
        break;
    }
}
