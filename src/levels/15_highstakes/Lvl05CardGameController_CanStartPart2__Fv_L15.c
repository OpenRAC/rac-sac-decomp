/* Lvl05CardGameController_CanStartPart2__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the player's health, returns from the arena and lets the second part
 * of the card game start.
 */

typedef struct PLAYER {
    char pad_000[0x274];
    float health; /* 0x274 */
    float maxHealth; /* 0x278 */
} PLAYER;

typedef struct ControllerState {
    char pad_00[0x64];
    unsigned char canStartPart2; /* 0x64 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state; /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern Moby *D_L15_0025A1F4;

extern void Lvl05CardGameController_ReturnFromArena__Fv(void);

void Lvl05CardGameController_CanStartPart2__Fv(void)
{
    PLAYER *player = g_pActivePlayer;
    ControllerState *state = D_L15_0025A1F4->state;

    player->health = player->maxHealth;
    Lvl05CardGameController_ReturnFromArena__Fv();
    state->canStartPart2 = 1;
}
