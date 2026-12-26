/* Update__12TakeDownFailf -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the failed takedown: moves the enemy with its animation, updates the
 * button prompt and switches the jet effect on the player on and off.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    AnimState *anim;                /* 0x48 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct StealthTakeDownButtonData {
    int unk_00;
} StealthTakeDownButtonData;

typedef struct ButtonConfig {
    float start;                    /* 0x00 */
    float end;                      /* 0x04 */
} ButtonConfig;

typedef struct TakeDownData {
    AnimTranslator translator;      /* 0x00 */
    StealthTakeDownButtonData button;   /* 0x68 */
} TakeDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct TakeDownFail {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} TakeDownFail;

typedef struct EffectCallback {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} EffectCallback;

extern EffectCallback g_klunkJet;
extern PLAYER *g_pActivePlayer;
extern const ButtonConfig D_L30_00298C40;

extern void StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(StealthTakeDownButtonData *button, float time, const ButtonConfig *config);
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

void Update__12TakeDownFailf(TakeDownFail *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    TakeDownData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    float half = dt * 0.5f;
    float time;

    AddTo(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&data->translator));

    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(&data->button, time, &D_L30_00298C40);
    if (time > D_L30_00298C40.end) {
        moby->anim->speed = 1.15f;
        player->moby->anim->speed = 1.15f;
    }

    if (ANIM_IS_AT(moby, 5.5333333f, half)) {
        StartJet(&g_klunkJet, player->moby);
    }
    if (ANIM_IS_AT(moby, 7.1f, half)) {
        StopJet(&g_klunkJet, player->moby);
    }
}
