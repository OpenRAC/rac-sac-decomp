/* LEDGEGRAB_ChangeSubstates__FP7RATCHET -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of the substate that the ledge grab changes to.
 */

typedef struct AnimState {
    char pad0[0x10];
    float speed;
} AnimState;

typedef struct Moby {
    char pad0[0x48];
    AnimState *animState;
} Moby;

typedef struct Ratchet {
    char pad0[0xB0];
    float weight;
    char padB4[0x1AC];
    Moby *moby;
    char pad264[0x158];
    int anim;
    char pad3C0[0x6FA];
    unsigned short substate;
    char padABC[0x4C];
    int climbing;
    char padB0C[0x174];
    unsigned int pendingState;
} Ratchet;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void LEDGEGRAB_ChangeSubstates__FP7RATCHET(Ratchet *self)
{
    if (self->substate == self->pendingState)
        return;
    switch (self->pendingState) {
    case 1:
        break;
    case 2:
        self->anim = 28;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 28, 0.2f, 0, 1, 0.0f);
        break;
    case 3:
        self->anim = 30;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 30, 0.2f, 0, 1, 0.0f);
        self->moby->animState->speed = 0.75f;
        break;
    case 4:
        self->anim = 31;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 31, 0.2f, 0, 1, 0.0f);
        self->moby->animState->speed = 0.75f;
        break;
    case 5:
        self->anim = 29;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 29, 0.1f, 0, 1, 0.0f);
        self->moby->animState->speed = 0.5f;
        break;
    case 6:
        self->climbing = 1;
        self->weight = 0.25f;
        self->anim = 4;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 4, 0.2f, 1, 1, 0.0f);
        break;
    }
    self->substate = self->pendingState;
}
