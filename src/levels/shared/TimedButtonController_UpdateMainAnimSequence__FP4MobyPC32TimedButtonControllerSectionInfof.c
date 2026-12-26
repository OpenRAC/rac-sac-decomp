/* TimedButtonController_UpdateMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the main animations of a section on the player: when the current one is done it goes
 * on with the next, and stores the time of the animation while it loops. Returns nonzero
 * when the elapsed half beats have reached the beat count of the song.
 * Two results that nothing reads, the range check of the animation time and a comparison of
 * the animation number with the beat count, leave no instruction of their own; the retail
 * code shows them in the copy of the time before its store and in the place and register of
 * the beat count's address.
 */

typedef struct Controls {
    char pad_00[0xA];
    unsigned char stopTranslator;           /* 0x0A */
    unsigned char startTranslator;          /* 0x0B */
    unsigned char unk_0C;                   /* 0x0C */
    unsigned char keepAnim;                 /* 0x0D */
    unsigned char storeAnim;                /* 0x0E */
} Controls;

typedef struct TimedButtonControllerData {
    char pad_00[0x10];
    int anim;                               /* 0x10 */
    float animTime;                         /* 0x14 */
    float beat;                             /* 0x18 */
} TimedButtonControllerData;

typedef struct Moby {
    char pad_00[0x54];
    Controls *params;                       /* 0x54 */
    TimedButtonControllerData *data;        /* 0x58 */
    char pad_5C[0x14];
    float startBeat;                        /* 0x70 */
} Moby;

typedef struct TimedButtonControllerSectionInfo {
    int id;                                 /* 0x00 */
    const unsigned int *anims;              /* 0x04 */
    int animCount;                          /* 0x08 */
} TimedButtonControllerSectionInfo;

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active;                   /* 0x60 */
} AnimTranslator;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xD70];
    unsigned char unk_FD4;                  /* 0xFD4 */
    void *anim;                             /* 0xFD8 */
    char pad_FDC[0x178];
    AnimTranslator translator;              /* 0x1154 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

/* Beat count of the song. */
extern int D_L02_00349428;

extern int MOBY_AnimIsLooping__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void *MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

static __inline__ int IsDone(const Moby *moby)
{
    return MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
}

/* Stores the time of a looping animation; tells whether the animation is done. */
static __inline__ int StoreTime(const Moby *moby, float *animTime)
{
    if (MOBY_AnimIsLooping__FPC4Moby(moby)) {
        int valid;
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        valid = time >= 0.0f && time <= 1.0f;
        *animTime = time;
        return IsDone(moby);
    }
    return IsDone(moby);
}

int TimedButtonController_UpdateMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(
    Moby *moby, const TimedButtonControllerSectionInfo *info, float beat)
{
    Controls *controls = moby->params;
    TimedButtonControllerData *data = moby->data;
    PLAYER *player = g_pActivePlayer;
    Moby *hero = player->moby;
    int past;

    if (info->animCount != 1) {
        if (StoreTime(hero, &data->animTime)) {
            data->animTime = 0.0f;
            data->anim++;
            if (data->anim > info->animCount - 1)
                data->anim = 0;
            if (!controls->keepAnim) {
                MOBY_SnapMobyAnim__FP4MobyUif(hero, info->anims[data->anim], 0.0f);
                if (controls->storeAnim) {
                    player->anim = MOBY_GetMobyAnim__FPC4Moby(player->moby);
                    player->unk_FD4 = 0;
                }
            }
            if (controls->startTranslator) {
                AnimTranslator_Stop__FP14AnimTranslator(&player->translator);
                AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
            }
        }
    }
    data->beat = beat;
    past = data->anim == 0 || data->anim > D_L02_00349428;
    return (beat - moby->startBeat) * 2.0f >= D_L02_00349428;
}
