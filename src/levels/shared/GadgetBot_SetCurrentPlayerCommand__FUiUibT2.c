/* GadgetBot_SetCurrentPlayerCommand__FUiUibT2 -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player's command to every living gadget bot close to the player and remembers
 * it, with its sound if asked for. When a bot is required and none took the command,
 * nothing is played or remembered.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64, bit 0 = in use */
    char pad_65[0x1B];
} Moby;

typedef struct BrainVtbl {
    char pad_00[0x78];
    short delta;                    /* 0x78 */
    short index;
    void (*setCommand)(void *self, unsigned int command);   /* 0x7C */
} BrainVtbl;

typedef struct BotBrain {
    char pad_00[8];
    BrainVtbl *vtbl;                /* 0x08 */
} BotBrain;

typedef struct GadgetBotState {
    char pad_00[0x28];
    BotBrain *brain;                /* 0x28 */
    char pad_2C[0x1D8];
    unsigned int command;           /* 0x204 */
} GadgetBotState;

typedef struct GadgetBotGlobals {
    char pad_00[0x6C];
    unsigned int command;           /* 0x6C */
    unsigned int target;            /* 0x70 */
} GadgetBotGlobals;

typedef struct SoundHandle {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SoundHandle;

/* The gadget bot the player controls. */
typedef struct PlayerBotRef {
    Moby *moby;                     /* 0x00 */
} PlayerBotRef;

extern GadgetBotGlobals D_L04_003D2638;
extern PlayerBotRef D_L04_00289A14;
extern int D_L04_002CCE00[];
extern SoundHandle D_L04_003CD910[];
extern int GadgetBot_IsDead__FP4Moby(Moby *self);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *handle, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void GadgetBot_SetCurrentPlayerCommand__FUiUibT2(unsigned int command, unsigned int target,
                                                 int needBot, int playSound)
{
    int accepted = 0;
    Moby *bot;
    Moby *end;

    D_L04_003D2638.command = command;
    bot = D_L04_00289A14.moby->type->mobys;
    end = bot + D_L04_00289A14.moby->type->numMobys;
    for (; bot != end; bot++) {
        if ((bot->flags & 1) && !GadgetBot_IsDead__FP4Moby(bot)
            && DistanceSquaredXZ(&bot->pos, &D_L04_00289A14.moby->pos) <= 36.0f) {
            GadgetBotState *state = bot->state;

            if (bot != D_L04_00289A14.moby) {
                BotBrain *brain = state->brain;

                brain->vtbl->setCommand((char *)brain + brain->vtbl->delta, command);
            }
            if (state->command != command) {
                state->command = command;
                accepted++;
            }
        }
    }
    if (needBot && accepted == 0)
        return;
    if (playSound)
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L04_003CD910[D_L04_002CCE00[command]], 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    D_L04_003D2638.target = target;
}
