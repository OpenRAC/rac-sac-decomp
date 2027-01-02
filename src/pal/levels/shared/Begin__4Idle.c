/* Begin__4Idle -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Returns the player to the standing animation, at once after animation 0x92
 * and with a short blend otherwise, and restarts the countdown to the fidget.
 */

struct Moby;

typedef struct Player {
    char pad_000[0x260];
    struct Moby *moby;                      /* 0x260 */
    char pad_264[0x158];
    int anim;                               /* 0x3BC */
} Player;

typedef struct IdleData {
    int fidgetTimer;                        /* 0x00 */
} IdleData;

typedef struct StateContext {
    char pad_00[0xC];
    IdleData *data;                         /* 0x0C */
    Player *player;                         /* 0x10 */
} StateContext;

typedef struct Idle {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} Idle;

extern void MOBY_SnapMobyAnim__FP4MobyUif(struct Moby *moby, unsigned int anim, float t);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *m, unsigned int anim, float blend, int a, int b, float start);

void Begin__4Idle(Idle *self)
{
    Player *player = self->context->player;
    IdleData *data = self->context->data;
    int anim = player->anim;

    player->anim = 0;
    if (anim == 0x92) {
        MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.15f, 0, 1, 0.0f);
    }
    data->fidgetTimer = 250;
}
