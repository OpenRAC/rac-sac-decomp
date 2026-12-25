/* OperaTicketManager_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the score, the queue of point texts and the combo counters, then takes the
 * score over from the last continue point. The score is cleared first and that zero
 * is never read.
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

typedef struct Counter {
    int value; /* 0x00 */
} Counter;

extern int D_L18_002144F8; /* score */
extern Counter D_L18_002144FC; /* score at the continue point */
extern unsigned int D_L18_00214500; /* queued texts */
extern unsigned int D_L18_00214504; /* first queued text */
extern float D_L18_00214508; /* time since the last queued text */
extern float D_L18_0021450C; /* delay of the next text above the player */

int OperaTicketManager_Init__FP4Moby(Moby *self)
{
    TicketManagerState *state = self->state;

    D_L18_002144F8 = 0;
    D_L18_0021450C = 0.0f;
    D_L18_00214508 = 0.0f;
    D_L18_00214500 = 0;
    D_L18_00214504 = 0;
    state->chainTime = 0.0f;
    state->chainKills = 0;
    state->chainPoints = 0;
    state->gadgetKillTime = 100.0f;
    state->playerKillTime = 100.0f;
    state->gadgetKillCount = 0;
    state->playerKillCount = 0;
    state->comboTime = 100.0f;
    state->comboCount = 0;
    D_L18_002144F8 = D_L18_002144FC.value;
    return 1;
}
