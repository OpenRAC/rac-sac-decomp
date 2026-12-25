/* Begin__16CasinoGuard_Talk -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the talk state: copies the heading the guard has now to the guard data and
 * to the state data, and starts the animation of the configuration.
 */

typedef struct VEC4 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
    float w;            /* 0x0C */
} VEC4;

typedef struct GuardData {
    char pad_00[0x58];
    VEC4 cur;           /* 0x58 */
} GuardData;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 dir;           /* 0x20 */
    char pad_30[0x28];
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct TalkTransient {
    unsigned char phase; /* 0x00 */
    char pad_01[3];
    VEC4 savedDir;       /* 0x04 */
} TalkTransient;

typedef struct TalkConfig {
    unsigned int startAnim; /* 0x00 */
} TalkConfig;

typedef struct StateMachine {
    char pad_00[0xC];
    TalkTransient *transient; /* 0x0C */
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Talk {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
    char pad_08[4];
    const TalkConfig *config; /* 0x0C */
    Moby *partner;      /* 0x10 */
    unsigned char done; /* 0x14 */
} CasinoGuard_Talk;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Begin__16CasinoGuard_Talk(CasinoGuard_Talk *self)
{
    Moby *moby = self->machine->moby;
    TalkTransient *transient = self->machine->transient;
    GuardData *data = moby->data;

    self->done = 0;
    Copy4(&data->cur, &moby->dir);
    Copy4(&transient->savedDir, &moby->dir);
    transient->phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->startAnim, 0.125f, 0, 1, 0.0f);
}
