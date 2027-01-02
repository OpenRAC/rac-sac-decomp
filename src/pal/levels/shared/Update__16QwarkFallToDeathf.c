/* Update__16QwarkFallToDeathf -- 256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets Qwark fall out of the level: updates the fall, counts down a timer of his moby
 * and, once it has run out, fades the screen to black and requests the restart of the level.
 */

typedef struct Moby {
    char pad_00[0x70];
    float timer;                            /* 0x70 */
} Moby;

typedef struct QwarkFall QwarkFall;

typedef struct QWARK {
    char pad_000[0xB0];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0x1AC];
    Moby *moby;                             /* 0x260 */
    int flags;                              /* 0x264 */
    char pad_268[0x154];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x6F4];
    float gravityMod;                       /* 0xAB4 */
    char pad_AB8[0x2C];
    char fall[0x18];                        /* 0xAE4 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkFallToDeath {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkFallToDeath;

extern void SharedUpdate__9QwarkFallf(QwarkFall *self, float time);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char up, unsigned char down,
    unsigned char mode, int flag);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(QWARK *player);

static __inline__ void RestoreGravityMod(QWARK *player)
{
    if (player->fallSpeed <= 0.0f && player->gravityMod > 0.0f) {
        player->gravityMod -= 0.00005f;
        if (player->gravityMod < 0.0f) {
            player->gravityMod = 0.0f;
        }
    }
}

void Update__16QwarkFallToDeathf(QwarkFallToDeath *self, float time)
{
    QWARK *player = self->states->player;

    player->flags &= ~0x20;
    RestoreGravityMod(player);
    SharedUpdate__9QwarkFallf((QwarkFall *)player->fall, time);
    player->moby->timer -= 1.0f;
    if (player->moby->timer <= 0.0f) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            player->anim = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
        }
    }
}
