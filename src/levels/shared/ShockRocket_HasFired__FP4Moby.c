/* ShockRocket_HasFired__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the shock rocket launcher into its fired mode: starts the recoil
 * animation and takes one round from the ammunition.
 */

typedef struct ShockRocketState {
    char pad_00[0x10];
    float timer;                    /* 0x10 */
    int unk_14;                     /* 0x14 */
} ShockRocketState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ShockRocketState *state;        /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                       /* 0x60 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void ShockRocket_HasFired__FP4Moby(Moby *self)
{
    ShockRocketState *state = self->state;
    GadgetData *data = GADGET_GetData__FUi(5);

    state->timer = 60.0f;
    state->unk_14 = 2;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.1f, 0, 1, 0.0f);
    self->mode = 8;
    data->ammo--;
}
