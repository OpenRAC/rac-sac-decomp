/* CLANK_Deactivate__FP6PLAYER -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the Clank player down: resets the map calibration of the level, fades
 * out the music, drops the enemy target, hides Clank, unlinks the player's
 * list node and leaves the states of both machines.
 * The result of GAMEMAP_SetCalibration is not used.
 */

struct State;

typedef struct StateMachine {
    struct State *first;
    struct State *current;
} StateMachine;

typedef struct Params {
    int music;               /* 0x00 */
} Params;

typedef struct Moby {
    char pad_00[0x54];
    Params *params;          /* 0x54 */
} Moby;

typedef struct ListNode {
    struct ListNode *next;   /* 0x00 */
    char pad_04[0xE - 0x4];
    unsigned char kind;      /* 0x0E */
    Moby *moby;              /* 0x10 */
    struct ListNode *prev;   /* 0x14 */
} ListNode;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;              /* 0x260 */
    char pad_264[0xA94 - 0x264];
    ListNode node;           /* 0xA94 */
    char pad_AAC[0xAB4 - 0xAAC];
    StateMachine machine;    /* 0xAB4 */
    char pad_ABC[0xD40 - 0xABC];
    StateMachine weaponMachine; /* 0xD40 */
} PLAYER;

extern int G_levelId;
extern int GAMEMAP_SetCalibration__FUiUi(unsigned int slot, unsigned int mode);
extern void LevelMusic_FadeOutCurrent__FUi(unsigned int slot);
extern void ENEMYTARGET_RemoveTarget__FPC4Moby(const Moby *moby);
extern void CLANK_Show__FP6PLAYERb(PLAYER *self, int show);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

static __inline__ void Unlink(ListNode *node)
{
    if (node->prev != 0) {
        node->prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

static __inline__ void SetMoby(ListNode *node, Moby *moby)
{
    node->moby = moby;
    node->kind = 2;
}

void CLANK_Deactivate__FP6PLAYER(PLAYER *self)
{
    GAMEMAP_SetCalibration__FUiUi(G_levelId, 0);
    SetMoby(&self->node, self->moby);
    if (self->moby->params->music != 0)
        LevelMusic_FadeOutCurrent__FUi(0);
    ENEMYTARGET_RemoveTarget__FPC4Moby(self->moby);
    CLANK_Show__FP6PLAYERb(self, 0);
    Unlink(&self->node);
    SetActiveState__12StateMachineP5State(&self->machine, 0);
    SetActiveState__12StateMachineP5State(&self->weaponMachine, 0);
}
