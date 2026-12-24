/* Begin__10JackGetHit -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the basic hit reaction and blends to the animation given by the settings
 * of the state.
 */

typedef struct ActorState {
    char pad_00[0x120];
    unsigned int anim;          /* 0x120 */
} ActorState;

typedef struct Moby {
    char pad_00[0x58];
    ActorState *state;          /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct GetHitSettings {
    unsigned int anim;          /* 0x00 */
} GetHitSettings;

typedef struct JackGetHit {
    int field_00;
    StateOwner *owner;          /* 0x04 */
    const void *vtable;         /* 0x08 */
    GetHitSettings *settings;   /* 0x0C */
} JackGetHit;

extern void Begin__11BasicGetHit(JackGetHit *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void BlendAnim(Moby *moby, unsigned int anim, float blend)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

void Begin__10JackGetHit(JackGetHit *self)
{
    Begin__11BasicGetHit(self);
    BlendAnim(self->owner->moby, self->settings->anim, 0.15f);
}
