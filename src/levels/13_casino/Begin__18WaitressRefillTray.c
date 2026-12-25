/* Begin__18WaitressRefillTray -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the refill: blends to the first animation of the waitress and enters the
 * first phase of the update.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateContext;

typedef struct WaitressRefillTray {
    char pad_00[4];
    StateContext *context; /* 0x04 */
    char pad_08[4];
    float timer;        /* 0x0C */
    unsigned char done; /* 0x10 */
} WaitressRefillTray;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__18WaitressRefillTray(WaitressRefillTray *self)
{
    Moby *moby = self->context->moby;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    moby->phase = 3;
    self->done = 0;
}
