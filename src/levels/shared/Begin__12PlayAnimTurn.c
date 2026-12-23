/* Begin__12PlayAnimTurn -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the character stands and starts the turning animation, or the
 * main one, from a random point when the configuration asks for it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    void *state;                            /* 0x58 */
} Moby;

typedef struct PlayAnimTurnConfig {
    int unk_00;                             /* 0x00 */
    int anim;                               /* 0x04 */
    int turnAnim;                           /* 0x08 */
    float duration;                         /* 0x0C */
    int unk_10;                             /* 0x10 */
    unsigned char randomStart;              /* 0x14 */
    unsigned char timed;                    /* 0x15 */
    unsigned char turnFirst;                /* 0x16 */
} PlayAnimTurnConfig;

typedef struct PlayAnimTurnData {
    float x, z;                             /* 0x00 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    float time;                             /* 0x10 */
    unsigned char finished;                 /* 0x14 */
    unsigned char unk_15;                   /* 0x15 */
    unsigned char unk_16;                   /* 0x16 */
} PlayAnimTurnData;

typedef struct StateMachine {
    char pad_00[0x0C];
    PlayAnimTurnData *data;                 /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const PlayAnimTurnConfig *config;       /* 0x0C */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void Begin__12PlayAnimTurn(State *self)
{
    Moby *moby = self->machine->moby;
    PlayAnimTurnData *data = self->machine->data;

    data->x = moby->pos.x;
    data->z = moby->pos.z;
    data->time = 0.0f;
    data->finished = 0;
    data->unk_15 = 0;
    data->unk_16 = 0;
    data->unk_08 = 0.0f;
    data->unk_0C = 0.0f;
    if (self->config->turnFirst && self->config->turnAnim != -1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, data->time);
    } else {
        float start;

        if (self->config->randomStart)
            start = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, self->config->anim) * Random();
        else
            start = 0.0f;
        if (self->config->anim != -1)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, start);
    }
}
