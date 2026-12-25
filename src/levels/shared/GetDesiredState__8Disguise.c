/* GetDesiredState__8Disguise -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the disguise until it was taken off: returns the idle state once the
 * animation that takes it off is over or was ended early.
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

typedef struct Disguise Disguise;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x928];
    State idle;                     /* 0xB8C */
} PLAYER;

typedef struct PlayerStates {
    char pad_00[0xC];
    DisguiseData *data;             /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} PlayerStates;

struct Disguise {
    int unk_00;
    PlayerStates *machine;          /* 0x04 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

State *GetDesiredState__8Disguise(Disguise *self)
{
    DisguiseData *data = self->machine->data;
    PLAYER *player = self->machine->player;

    if ((data->substate == 2 && MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) || data->substate == 3) {
        return &player->idle;
    }
    return (State *)self;
}
