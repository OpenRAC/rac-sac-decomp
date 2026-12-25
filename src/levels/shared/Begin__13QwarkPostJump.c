/* Begin__13QwarkPostJump -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the jump of Qwark: stops his fall, lets his height ease from where he stands and
 * snaps to the landing animation.
 */

typedef struct AnimMixer {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} AnimMixer;

typedef struct Moby {
    char pad_00[0x48];
    AnimMixer *mixer;                       /* 0x48 */
} Moby;

typedef struct QWARK {
    char pad_000[0x34];
    float posY;                             /* 0x034 */
    char pad_038[0x78];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0x120];
    float height;                           /* 0x1D4 */
    float heightTarget;                     /* 0x1D8 */
    float heightSpeed;                      /* 0x1DC */
    char pad_1E0[0x80];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x158];
    int anim;                               /* 0x3BC */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkPostJump {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkPostJump;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Begin__13QwarkPostJump(QwarkPostJump *self)
{
    QWARK *player = self->states->player;

    player->fallSpeed = 0.0f;
    player->heightTarget = player->posY;
    player->height = player->posY;
    player->heightSpeed = 0.0f;
    player->anim = 5;
    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 5, 0.0f);
    player->moby->mixer->speed = 1.0f;
}
