/* HUD_UpdateForcedModeCounter__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time during which the HUD mode is forced, and ends the forced mode when it is over.
 * The retail code also stores the counter a second time.
 */

extern int D_L01_0025CD20;
extern int D_L01_0025CD18;

/* Takes one from a counter that has not reached zero and returns what is left. */
static __inline__ int CountDown(int *counter)
{
    if (*counter != 0) {
        *counter -= 1;
        return *counter;
    }
    return 0;
}

static __inline__ void Tick(int *counter)
{
    *counter = CountDown(counter);
}

void HUD_UpdateForcedModeCounter__Fv(void)
{
    Tick(&D_L01_0025CD20);
    if (D_L01_0025CD20 == 0) {
        D_L01_0025CD18 = 0;
    }
}
