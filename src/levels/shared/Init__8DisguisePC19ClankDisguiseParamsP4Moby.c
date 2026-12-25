/* Init__8DisguisePC19ClankDisguiseParamsP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the parameters and the prop of a disguise and starts the animations of
 * the prop and of the player at the speed of the parameters.
 */

typedef struct SkelAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} SkelAnim;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    SkelAnim *anim;                 /* 0x48 */
} Moby;

typedef struct ClankDisguiseParams {
    unsigned int anim;              /* 0x00 */
    char pad_04[8];
    int bone;                       /* 0x0C, -1 for none */
    float animSpeed;                /* 0x10 */
} ClankDisguiseParams;

typedef struct DisguiseData {
    Moby *moby;                     /* 0x00 */
    int substate;                   /* 0x04 */
    const ClankDisguiseParams *params;      /* 0x08 */
    unsigned int savedContext;      /* 0x0C */
} DisguiseData;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    unsigned int anim;              /* 0x3BC */
} PLAYER;

typedef struct PlayerStates {
    char pad_00[0xC];
    DisguiseData *data;             /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} PlayerStates;

typedef struct Disguise {
    int unk_00;
    PlayerStates *machine;          /* 0x04 */
    char pad_08[0xC];
} Disguise;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ void StartAnim(PLAYER *player, unsigned int anim)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, 0.15f, 0, 1, 0.0f);
}

void Init__8DisguisePC19ClankDisguiseParamsP4Moby(Disguise *self, const ClankDisguiseParams *params, Moby *moby)
{
    DisguiseData *data = self->machine->data;
    PLAYER *player;

    data->params = params;
    data->moby = moby;
    if (moby != 0) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        data->moby->anim->speed = data->params->animSpeed;
    }
    player = self->machine->player;
    StartAnim(player, params->anim);
    player->moby->anim->speed = data->params->animSpeed;
}
