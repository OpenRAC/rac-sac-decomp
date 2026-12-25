/* RemoveDisguise__8Disguise -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts taking the disguise off: the prop and the player blend to their removal
 * animations, both at the speed of the configuration.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    unsigned int flags;             /* 0x264 */
    char pad_268[0x154];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0xE30];
    unsigned int stealthFlags;      /* 0x11F0 */
} PLAYER;

typedef struct DisguiseConfig {
    int unk_00;
    unsigned int idleAnim;          /* 0x04 */
    unsigned int removeAnim;        /* 0x08 */
    char pad_0C[8];
    float removeSpeed;              /* 0x14 */
} DisguiseConfig;

typedef struct DisguiseData {
    Moby *prop;                     /* 0x00 */
    unsigned int phase;             /* 0x04 */
    const DisguiseConfig *config;   /* 0x08 */
} DisguiseData;

typedef struct StateMachine {
    char pad_00[0xC];
    DisguiseData *data;             /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct Disguise {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Disguise;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

static __inline__ void BlendPlayerAnim(PLAYER *player, unsigned int anim)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, 0.15f, 0, 1, 0.0f);
}

void RemoveDisguise__8Disguise(Disguise *self)
{
    DisguiseData *data = self->machine->data;
    PLAYER *player = self->machine->player;

    if (data->prop != 0) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(data->prop, 2, 0.125f, 0, 1, 0.0f);
        data->prop->anim->speed = data->config->removeSpeed;
    }
    data->phase = 2;
    BlendPlayerAnim(player, data->config->removeAnim);
    player->moby->anim->speed = data->config->removeSpeed;
    player->stealthFlags |= 2;
}
