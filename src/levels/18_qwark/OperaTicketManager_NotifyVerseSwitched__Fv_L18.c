/* OperaTicketManager_NotifyVerseSwitched__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the counters that last for one verse, when a ticket manager exists.
 */

typedef struct TicketManagerState {
    float chainTime; /* 0x00 */
    int chainKills; /* 0x04 */
    int chainPoints; /* 0x08 */
    float gadgetKillTime; /* 0x0C */
    float playerKillTime; /* 0x10 */
    unsigned int gadgetKillCount; /* 0x14 */
    unsigned int playerKillCount; /* 0x18 */
    float comboTime; /* 0x1C */
    unsigned int comboCount; /* 0x20 */
} TicketManagerState;

typedef struct Moby {
    char pad_00[0x58];
    TicketManagerState *state; /* 0x58 */
} Moby;

typedef struct TicketManagerType {
    char pad_00[0xC];
    Moby *instance; /* 0x0C */
} TicketManagerType;

extern TicketManagerType *D_L18_002144F4;

void OperaTicketManager_NotifyVerseSwitched__Fv(void)
{
    if (D_L18_002144F4 && D_L18_002144F4->instance) {
        TicketManagerState *state = D_L18_002144F4->instance->state;

        state->playerKillCount = 0;
        state->gadgetKillCount = 0;
        state->comboCount = 0;
    }
}
