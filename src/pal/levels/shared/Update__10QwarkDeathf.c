/* Update__10QwarkDeathf -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Once the death animation is over and no help is shown, fades the screen to black, then
 * requests the restart of the level and stops and releases the effects still in the
 * player's list. The result of the stop call is not used.
 */

typedef struct Moby Moby;

typedef struct EffectVtbl {
    char pad_00[0x10];
    short releaseDelta;                     /* 0x10 */
    void (*release)(void *self, Moby *moby); /* 0x14 */
    char pad_18[0x8];
    short stopDelta;                        /* 0x20 */
    int (*stop)(void *self, Moby *moby);    /* 0x24 */
} EffectVtbl;

typedef struct Effect {
    struct Effect *next;                /* 0x00 */
    int unk_04;
    const EffectVtbl *vtbl;             /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *first;                      /* 0x00 */
} EffectList;

typedef struct QWARK {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    int flags;                              /* 0x264 */
    char pad_268[0x10B];
    unsigned char unk_373;                  /* 0x373 */
    char pad_374[0x48];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x1B0];
    EffectList effects;                 /* 0x570 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkDeath {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkDeath;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char up, unsigned char down,
    unsigned char mode, int flag);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(QWARK *player);

static __inline__ void ReleaseAll(EffectList *list, Moby *moby)
{
    while (list->first != 0) {
        Effect *item = list->first;

        item->vtbl->stop((char *)item + item->vtbl->stopDelta, moby);
        item->vtbl->release((char *)item + item->vtbl->releaseDelta, moby);
    }
}

void Update__10QwarkDeathf(QwarkDeath *self, float time)
{
    QWARK *player = self->states->player;

    player->unk_373 = 1;
    player->flags &= ~0x20;
    player->flags |= 2;
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1) && !HUDHELP_IsHelpShowing__Fv()) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            player->anim = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
            ReleaseAll(&player->effects, player->moby);
        }
    }
}
