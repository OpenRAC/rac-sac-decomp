/* Begin__18JackHenchbotLaunch -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blends to the first launch animation and restarts the phase and timer of the moby.
 */

typedef struct ActorState {
    char pad_00[0x120];
    unsigned int anim;          /* 0x120 */
} ActorState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    ActorState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct JackHenchbotLaunch {
    int field_00;
    StateOwner *owner;          /* 0x04 */
} JackHenchbotLaunch;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void BlendAnim(Moby *moby, unsigned int anim, float blend)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

void Begin__18JackHenchbotLaunch(JackHenchbotLaunch *self)
{
    Moby *moby = self->owner->moby;

    BlendAnim(moby, 16, 0.15f);
    moby->phase = 0;
    moby->timer = 75.0f;
}
