/* WaitressTray_GetNextDrinkReady__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the tray to its next drink, the first one after the last.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    struct TrayState *state; /* 0x58 */
} Moby;

typedef struct TrayState {
    Moby *drinks[4]; /* 0x00 */
    char pad_10;
    unsigned char next; /* 0x11 */
} TrayState;

void WaitressTray_GetNextDrinkReady__FP4Moby(Moby *self)
{
    TrayState *state = self->state;

    self->mode = 6;
    state->next++;
    if (state->next >= 4)
        state->next = 0;
}
