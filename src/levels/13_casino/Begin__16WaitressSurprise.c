/* Begin__16WaitressSurprise -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The waitress sees Clank: she throws her tray and she is offered to the
 * camera as its focus. Whether the camera took her is not used.
 */

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward; /* 0x20 */
    char pad_30[0x28];
    struct WaitressState *state; /* 0x58 */
} Moby;

typedef struct WaitressState {
    char pad_00[0x24];
    VEC4 facing; /* 0x24 */
    char pad_34[0x30];
    Moby *tray; /* 0x64 */
} WaitressState;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateContext;

typedef struct WaitressSurprise {
    char pad_00[4];
    StateContext *context; /* 0x04 */
} WaitressSurprise;

extern void Begin__13BasicPlayAnim(void *self);
extern void WaitressTray_Throw__FP4Moby(Moby *tray);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int Level05CasinoController_SetCamFocusMoby__FP4Moby(Moby *moby);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Begin__16WaitressSurprise(WaitressSurprise *self)
{
    Moby *moby;
    WaitressState *state;

    Begin__13BasicPlayAnim(self);
    moby = self->context->moby;
    state = moby->state;
    WaitressTray_Throw__FP4Moby(state->tray);
    Copy4(&state->facing, &moby->forward);
    CONTROLLER_SetActiveContext__FUi(0x1000);
    Level05CasinoController_SetCamFocusMoby__FP4Moby(moby);
}
