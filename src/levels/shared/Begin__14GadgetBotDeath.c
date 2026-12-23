/* Begin__14GadgetBotDeath -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death animation of the bot unless it already plays, empties its
 * health and asks for another bot when the player controlled this one.
 */

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct GadgetBotData {
    char pad_000[0x210];
    float health;                   /* 0x210 */
} GadgetBotData;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    GadgetBotData *data;            /* 0x58 */
} Moby;

typedef struct ActiveBot {
    Moby *moby;
} ActiveBot;

extern ActiveBot D_L04_00289A14;        /* the bot under the player's control */
extern unsigned char D_L04_00289A1C;    /* a switch was requested */

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);

void Begin__14GadgetBotDeath(State *self)
{
    Moby *moby = self->machine->moby;
    GadgetBotData *data = moby->data;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) != 1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
        moby->anim->speed = 1.0f;
        data->health = 0.0f;
        if (moby == D_L04_00289A14.moby)
            D_L04_00289A1C = 1;
    }
}
