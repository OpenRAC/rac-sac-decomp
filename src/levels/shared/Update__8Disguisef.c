/* Update__8Disguisef -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the disguise: once it is put on the player idles in it, a button starts
 * its removal, and during the removal another set of buttons selects phase 3.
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
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void RemoveDisguise__8Disguise(Disguise *self);

static __inline__ void BlendPlayerAnim(PLAYER *player, unsigned int anim)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, 0.15f, 0, 1, 0.0f);
}

void Update__8Disguisef(Disguise *self, float timeStep)
{
    DisguiseData *data = self->machine->data;
    PLAYER *player = self->machine->player;

    player->flags |= 2;
    switch (data->phase) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            if (data->prop != 0)
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(data->prop, 1, 0.125f, 0, 1, 0.0f);
            data->phase = 1;
            BlendPlayerAnim(player, data->config->idleAnim);
        }
        break;
    case 1:
        if (CONTROLLER_GetButtonsPressed__FUi(0x40) & 0x10)
            RemoveDisguise__8Disguise(self);
        break;
    case 2:
        if (CONTROLLER_GetButtonsPressed__FUi(0x40) & 0xE0)
            data->phase = 3;
        break;
    }
}
