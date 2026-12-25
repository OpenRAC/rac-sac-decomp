/* PostAnimCallback__14GadgetBotSwingP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the bot by the translation of its swing animation while its
 * translator is in state 3.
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

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char state;            /* 0x60 */
} AnimTranslator;

typedef struct GadgetBot {
    AnimTranslator translator;      /* 0x00 */
} GadgetBot;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

struct MATRIX4;

extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(AnimTranslator *translator, Moby *moby, struct MATRIX4 *matrix);
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void GadgetBot_Moved__FP4Moby(Moby *moby);

static __inline__ void Add(VEC3 *out, const VEC3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

void PostAnimCallback__14GadgetBotSwingP4Moby(State *self, Moby *moby)
{
    GadgetBot *bot = self->machine->owner;

    AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(&bot->translator, moby, 0);
    if (bot->translator.state == 3) {
        Add(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&bot->translator));
        GadgetBot_Moved__FP4Moby(moby);
    }
}
