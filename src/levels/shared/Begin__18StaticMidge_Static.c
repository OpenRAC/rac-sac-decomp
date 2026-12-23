/* Begin__18StaticMidge_Static -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the static attack: plays its animation and forgets the bolts and
 * particles of the previous one.
 */

typedef struct MidgeState {
    char pad_00[0x3F0];
    unsigned char awayFromHome; /* 0x3F0 */
} MidgeState;

typedef struct Moby {
    char pad_00[0x58];
    MidgeState *state;          /* 0x58 */
    char pad_5C[0x14];
    float speed;                /* 0x70 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct StaticParams {
    unsigned int anim;          /* 0x00 */
} StaticParams;

typedef struct StaticMidge_Static {
    int unk_00;
    StateContext *context;      /* 0x04 */
    int unk_08;
    StaticParams *params;       /* 0x0C */
    unsigned char finished;     /* 0x10 */
    char pad_11[0x17];
    unsigned int bolts[3];      /* 0x28 */
    float cooldown;             /* 0x34 */
    float emission;             /* 0x38 */
} StaticMidge_Static;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__18StaticMidge_Static(StaticMidge_Static *self)
{
    Moby *moby = self->context->moby;
    unsigned int i;

    moby->state->awayFromHome = 1;
    self->finished = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->anim, 0.125f, 0, 1, 0.0f);
    moby->speed = 0.0f;
    for (i = 0; i < 3; i++)
        self->bolts[i] = 0;
    self->emission = 0.0f;
}
