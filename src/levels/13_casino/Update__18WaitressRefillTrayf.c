/* Update__18WaitressRefillTrayf -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the tray down, waits three seconds while it is refilled and picks it up.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    struct WaitressState *state; /* 0x58 */
} Moby;

typedef struct WaitressState {
    char pad_00[0x64];
    Moby *tray; /* 0x64 */
} WaitressState;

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

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void WaitressTray_Refill__FP4Moby(Moby *tray);

void Update__18WaitressRefillTrayf(WaitressRefillTray *self, float dt)
{
    Moby *moby = self->context->moby;
    WaitressState *state = moby->state;

    switch (moby->phase) {
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->timer = 3.0f;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
            moby->phase = 4;
            WaitressTray_Refill__FP4Moby(state->tray);
        }
        break;
    case 4:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
            moby->phase = 5;
        }
        break;
    case 5:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            self->done = 1;
        break;
    }
}
