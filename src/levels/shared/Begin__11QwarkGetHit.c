/* Begin__11QwarkGetHit -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the hit animation of Qwark at normal speed.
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
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x158];
    int anim;                               /* 0x3BC */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkGetHit {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkGetHit;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void Begin__11QwarkGetHit(QwarkGetHit *self)
{
    QWARK *player = self->states->player;

    player->anim = 9;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 9, 0.15f, 0, 1, 0.0f);
    player->moby->mixer->speed = 1.0f;
}
