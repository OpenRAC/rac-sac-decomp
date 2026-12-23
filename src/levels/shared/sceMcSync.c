/* sceMcSync -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks, or waits for when mode is 0, the end of the current memory card
 * request. Returns 1 when it is finished, 0 when it is still running and -1
 * when there is none.
 */

extern int D_FE_0010A900;
extern int D_FE_0010A904;
extern int D_FE_0010A908;
extern int D_FE_00253880;
extern int PollSema(int);
extern int WaitSema(int);
extern int SignalSema(int);

int sceMcSync(int mode, int *cmd, int *result)
{
    int busy;

    if (D_FE_0010A900 == 0) {
        return -1;
    }
    if (PollSema(D_FE_0010A908) < 0) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (mode == 0 && busy) {
        WaitSema(D_FE_0010A908);
        busy = 0;
    }
    busy = !busy;
    if (cmd != 0) {
        *cmd = D_FE_0010A900;
    }
    if (busy) {
        D_FE_0010A900 = 0;
        if (result != 0) {
            *result = D_FE_00253880;
        }
        SignalSema(D_FE_0010A904);
    }
    return busy;
}
