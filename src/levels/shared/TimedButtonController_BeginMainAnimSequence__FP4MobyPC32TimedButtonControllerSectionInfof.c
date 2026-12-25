/* TimedButtonController_BeginMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the main animation of a section on the player, stopping or starting the
 * animation translator as the controller asks, and stores the start beat.
 */

typedef struct Controls {
    char pad_00[0xA];
    unsigned char stopTranslator;           /* 0x0A */
    unsigned char startTranslator;          /* 0x0B */
    unsigned char unk_0C;                   /* 0x0C */
    unsigned char keepAnim;                 /* 0x0D */
    unsigned char storeAnim;                /* 0x0E */
} Controls;

typedef struct Moby {
    char pad_00[0x54];
    Controls *params;                       /* 0x54 */
    char pad_58[0x18];
    float startBeat;                        /* 0x70 */
} Moby;

typedef struct TimedButtonControllerSectionInfo {
    int id;                                 /* 0x00 */
    const unsigned int *anims;              /* 0x04 */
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
    int anim;                               /* 0xFD8 */
    char pad_FDC[0x178];
    AnimTranslator translator;              /* 0x1154 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

void TimedButtonController_BeginMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(Moby *moby, const TimedButtonControllerSectionInfo *info, float beat)
{
    Controls *controls = moby->params;
    PLAYER *player = g_pActivePlayer;

    if (controls->stopTranslator) {
        AnimTranslator_Stop__FP14AnimTranslator(&player->translator);
    }
    if (controls->startTranslator) {
        AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
    }
    if (!controls->keepAnim) {
        if (G_levelId == 2 && info->id == 0x43) {
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, info->anims[0], 0.15f);
        } else {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, info->anims[0], 0.15f, 0, 1, 0.0f);
        }
        if (controls->storeAnim) {
            player->anim = MOBY_GetMobyAnim__FPC4Moby(player->moby);
            player->unk_FD4 = 0;
        }
    }
    moby->startBeat = beat;
}
