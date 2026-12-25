/* PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a player, ties it to its function table and its moby, resets it, sets up its
 * list node and restores the power level that its saved experience is worth.
 * The result of the level change is dropped.
 */

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x44];
    int hero; /* 0x44 */
} PLR_VTABLE;

typedef struct ListNode {
    struct ListNode *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char type; /* 0x0E */
    char pad_0F;
    void *owner; /* 0x10 */
    int unk_14;
} ListNode;

typedef struct {
    char pad_000[0x260];
    Moby *moby;         /* 0x260 */
    unsigned int flags; /* 0x264 */
    char pad_268[4];
    int vehicle; /* 0x26C */
    char pad_270[0x144];
    int unk_3B4;
    int unk_3B8;
    char pad_3BC[0x1B8];
    const PLR_VTABLE *vtable; /* 0x574 */
    char pad_578[0x1FC];
    int level; /* 0x774 */
    char pad_778[0x31C];
    ListNode node; /* 0xA94 */
    char pad_AAC[8];
} PLAYER;

typedef struct {
    unsigned int experience;
    char pad_04[0x30];
} HeroData;

typedef struct {
    char pad_00000[0x198FC];
    HeroData heroes[4]; /* 0x198FC */
} GlobalVars;

typedef struct {
    int level;
} HeroPowerLevelData;

typedef struct {
    char pad_00[0x60];
    int unk_60;
} GadgetData;

typedef struct {
    GlobalVars *vars;
} GlobalVarsRef;

extern GlobalVarsRef pGV;
extern PLAYER *g_pLastInitPlayer;

extern void *memset(void *dst, int value, unsigned int size);
extern void PLAYER_Reset__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern HeroPowerLevelData *GLOBALVARS_GetHeroPowerLevelDataByExperience__FP6PLAYERUi(PLAYER *player, unsigned int experience);
extern int PLAYER_SetPlayerCurrentLevel__FP6PLAYERUib(PLAYER *player, unsigned int level, int restore);

static __inline__ void InitNode(ListNode *node, int type, void *owner)
{
    node->type = type;
    node->owner = owner;
    node->unk_14 = 0;
    node->next = 0;
}

void PLAYER_Init__FP6PLAYERPC10PLR_VTABLEP4Moby(PLAYER *self, const PLR_VTABLE *vtable, Moby *moby)
{
    HeroPowerLevelData *data;

    memset(self, 0, 0xAB4);
    self->vtable = vtable;
    self->moby = moby;
    PLAYER_Reset__FP6PLAYER(self);
    self->unk_3B4 = 0;
    self->unk_3B8 = 0;
    self->vehicle = 0;
    self->flags &= ~0x800000;
    self->flags |= 0x4000000;
    GADGET_GetData__FUi(20)->unk_60 = 0;
    InitNode(&self->node, 2, self->moby);
    g_pLastInitPlayer = self;
    if (pGV.vars != 0) {
        data = GLOBALVARS_GetHeroPowerLevelDataByExperience__FP6PLAYERUi(self, pGV.vars->heroes[self->vtable->hero].experience);
        if (data != 0) {
            self->level = data->level;
            PLAYER_SetPlayerCurrentLevel__FP6PLAYERUib(self, self->level, 1);
        } else {
            self->level = 0;
        }
    }
}
