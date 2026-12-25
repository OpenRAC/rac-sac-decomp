/* Begin__10Hypnotized -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hypnotized state: clears its phase and time and plays the configured
 * animation at the configured speed.
 */

typedef struct HypnotizedConfig {
    unsigned int starBone;          /* 0x00 */
    unsigned int starSpread;        /* 0x04 */
    unsigned int anim;              /* 0x08 */
    float animSpeed;                /* 0x0C */
} HypnotizedConfig;

typedef struct HypnotizedData {
    char pad_00[4];
    unsigned int phase;             /* 0x04 */
    float time;                     /* 0x08 */
} HypnotizedData;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

typedef struct StateContext {
    char pad_00[0xC];
    HypnotizedData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct Hypnotized {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const HypnotizedConfig *config; /* 0x0C */
} Hypnotized;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__10Hypnotized(Hypnotized *self)
{
    HypnotizedData *data = self->context->data;
    Moby *moby = self->context->moby;

    data->time = 0.0f;
    data->phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.05f, 0, 1, data->time);
    moby->anim->speed = self->config->animSpeed;
}
