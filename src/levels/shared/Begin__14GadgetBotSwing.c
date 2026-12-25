/* Begin__14GadgetBotSwing -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the swing: resets the animation translator, blends to the swing
 * animation at normal speed and clears the horizontal velocity of the bot.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;
struct GadgetBot;
struct StateMachine;

typedef struct State {
    struct State *next;             /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *table;              /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    struct GadgetBot *owner;        /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct GadgetBot {
    char translator[0x88];
    float velX;                     /* 0x88 */
    float velZ;                     /* 0x8C */
} GadgetBot;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

struct AnimTranslator;

extern const VEC3 g_zeroVec3;
extern void AnimTranslator_Init__FP14AnimTranslatori(struct AnimTranslator *translator, int bone);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

static __inline__ void SetVelocity(GadgetBot *bot, const VEC3 *vel)
{
    bot->velX = vel->x;
    bot->velZ = vel->z;
}

void Begin__14GadgetBotSwing(State *self)
{
    GadgetBot *bot = self->machine->owner;
    Moby *moby = self->machine->moby;

    AnimTranslator_Init__FP14AnimTranslatori((struct AnimTranslator *)bot, 7);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
    SetVelocity(bot, &g_zeroVec3);
    moby->anim->speed = 1.0f;
}
