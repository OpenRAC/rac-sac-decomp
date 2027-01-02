/* ArenaFailureTrigger_StartChallenge__FP4MobyT0 -- 428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts watching a challenge: sets its time limit, takes away the weapons it forbids
 * and puts an allowed one in the player's hand.
 */

typedef struct Moby {
    char pad_00[0x40];
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER PLAYER;

typedef struct PlayerTable {
    char pad_00[0x38];
    void (*refreshWeapon)(PLAYER *self); /* 0x38 */
} PlayerTable;

struct PLAYER {
    char pad_000[0x274];
    float health;                   /* 0x274 */
    char pad_278[0xD4];
    unsigned int weapon;            /* 0x34C */
    int field_350;                  /* 0x350 */
    char pad_354[0x10];
    int field_364;                  /* 0x364 */
    char pad_368[0x20C];
    const PlayerTable *table;       /* 0x574 */
};

typedef struct GlobalVars {
    char pad_00000[0x198D4];
    unsigned int lastWeapon;        /* 0x198D4 */
} GlobalVars;

#define FIRST_WEAPON 2
#define WEAPON_COUNT 9

typedef struct ArenaFailureTriggerParams {
    char pad_00[7];
    unsigned char allowed[WEAPON_COUNT]; /* 0x07 */
    char pad_10[4];
    float timeLimit;                /* 0x14 */
} ArenaFailureTriggerParams;

typedef struct ArenaFailureTriggerState {
    Moby *controller;               /* 0x00 */
    char pad_04[0x14];
    int conditionCount;             /* 0x18 */
    float startHealth;              /* 0x1C */
} ArenaFailureTriggerState;

extern PLAYER *g_pActivePlayer;
extern struct {
    GlobalVars *vars;               /* 0x00 */
} pGV;
extern unsigned int g_weaponDefaultGadget;
extern unsigned char D_L03_00294A9C;
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(
    unsigned int gadget, int status, int notify);

void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *self, Moby *controller)
{
    PLAYER *player = g_pActivePlayer;
    ArenaFailureTriggerParams *params = self->params;
    ArenaFailureTriggerState *state = self->state;
    int needWeapon = 0;
    unsigned int weapon;
    int i;

    self->mode = 1;
    self->timer = (int)(params->timeLimit * 25.0f);
    state->controller = controller;
    state->conditionCount = 0;
    state->startHealth = player->health;

    weapon = pGV.vars->lastWeapon;
    if (weapon != 0 && params->allowed[weapon - FIRST_WEAPON] && GADGET_PlayerHasGadget__FUi(weapon)) {
        player->weapon = weapon;
    } else if (params->allowed[g_weaponDefaultGadget - FIRST_WEAPON]
               && GADGET_PlayerHasGadget__FUi(g_weaponDefaultGadget)) {
        player->weapon = g_weaponDefaultGadget;
    } else {
        player->weapon = 0;
        needWeapon = 1;
    }

    for (i = 0; i < WEAPON_COUNT; i++) {
        unsigned int gadget = i + FIRST_WEAPON;

        if (!params->allowed[i]) {
            if (GADGET_PlayerHasGadget__FUi(gadget))
                GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(gadget, 2, 0);
        } else if (needWeapon && GADGET_PlayerHasGadget__FUi(gadget)) {
            player->weapon = gadget;
            needWeapon = 0;
        }
    }
    if (needWeapon)
        player->weapon = 0;
    player->field_364 = 1;
    player->field_350 = 0;
    player->table->refreshWeapon(player);
    D_L03_00294A9C = 1;
}
