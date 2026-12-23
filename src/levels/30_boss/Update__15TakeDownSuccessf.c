/* Update__15TakeDownSuccessf -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the successful takedown: moves the enemy with its animation and
 * switches the jet effect on it on and off.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    AnimTranslator *translator;     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct TakeDownSuccess {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} TakeDownSuccess;

typedef struct EffectCallback {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} EffectCallback;

extern EffectCallback g_klunkJet;
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int AttachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby);
extern int DetachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby);

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

/* True while the animation is within `half` seconds of `time`. */
#define ANIM_IS_AT(moby, time, half) \
    (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= (time) - (half) \
     && MOBY_GetMobyAnimTime__FPC4Moby(moby) <= (time) + (half))

static __inline__ void StartJet(EffectCallback *jet, Moby *moby)
{
    jet->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xF61F2F65, 0xA05BE780, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    AttachEffect__14EffectCallbackP4Moby(jet, moby);
}

static __inline__ void StopJet(EffectCallback *jet, Moby *moby)
{
    SOUND_StopPositionalSound__FUib(jet->sound, 1);
    DetachEffect__14EffectCallbackP4Moby(jet, moby);
}

void Update__15TakeDownSuccessf(TakeDownSuccess *self, float dt)
{
    Moby *moby = self->machine->moby;
    float half = dt * 0.5f;

    AddTo(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(self->machine->translator));

    if (ANIM_IS_AT(moby, 5.5333333f, half)) {
        StartJet(&g_klunkJet, moby);
    }
    if (ANIM_IS_AT(moby, 7.1f, half)) {
        StopJet(&g_klunkJet, moby);
    }
}
