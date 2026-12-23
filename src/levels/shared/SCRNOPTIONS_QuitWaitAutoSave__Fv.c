/* SCRNOPTIONS_QuitWaitAutoSave__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 once no prompt or memory card work is pending; a pending autosave
 * is requested first and keeps the caller waiting.
 */

extern unsigned char D_L01_002630FC;
extern int G_levelId;

extern int HUDPROMQ_IsShowing__Fv(void);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_RequestAutoSave__Fib(int levelId, int force);

int SCRNOPTIONS_QuitWaitAutoSave__Fv(void)
{
    if (HUDPROMQ_IsShowing__Fv() || MEMCARDCLIENT_MemcardIsBusy__Fb(1))
        return 0;
    if (D_L01_002630FC) {
        D_L01_002630FC = 0;
        MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
        return 0;
    }
    return 1;
}
