/* Begin__20AmoeboidSmall_Spewed -- 116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the spewed state: blends the owning moby into its airborne
 * animation, sets the state timer to six frames and marks the moby's
 * parameters with the spewed mode.
 */

typedef struct Params {
    char pad_00[0x31];
    unsigned char mode;         /* 0x31 */
} Params;

typedef struct Moby {
    char pad_00[0x54];
    Params *params;             /* 0x54 */
} Moby;

typedef struct SpewedData {
    Moby *parent;               /* 0x00 */
    float timer;                /* 0x04 */
} SpewedData;

typedef struct StateContext {
    char pad_00[0xC];
    SpewedData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct SpewedState {
    int unk_00;
    StateContext *context;      /* 0x04 */
} SpewedState;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__20AmoeboidSmall_Spewed(SpewedState *self)
{
    Moby *moby = self->context->moby;
    Params *params = moby->params;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
    self->context->data->timer = 6.0f * (1.0f / 50.0f);
    params->mode = 3;
}
