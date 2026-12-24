/* GCS_ReplayOption_QuitWaitAutoSave__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player can quit: no message is showing, the memory card is free and the
 * automatic save, asked for here the first time, is over.
 */

extern unsigned char D_L24_0022164C;        /* a save is still to be asked for */
extern int HUDPROMQ_IsShowing__Fv(void);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force);

int GCS_ReplayOption_QuitWaitAutoSave__Fv(void)
{
    if (HUDPROMQ_IsShowing__Fv()) {
        return 0;
    }
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
        return 0;
    }
    if (D_L24_0022164C) {
        D_L24_0022164C = 0;
        MEMCARDCLIENT_RequestAutoSave__Fib(30, 0);
        return 0;
    }
    return 1;
}
