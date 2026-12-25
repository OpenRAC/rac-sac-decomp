/* MEMCARDCLIENT_FlushQueuedAutoSaveIfAny__Fv -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops queueing auto saves, allows memory card operations again and requests
 * the auto save that was queued, if there is one.
 */

extern unsigned char D_FE_00108ACC;
extern unsigned char D_FE_00108ACD;
extern int D_FE_00108AD0;

extern void MEMCARDCLIENT_SetSupressMemcardOperation__Fb(int suppress);
extern int MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force);

int MEMCARDCLIENT_FlushQueuedAutoSaveIfAny__Fv(void)
{
    D_FE_00108ACC = 0;
    MEMCARDCLIENT_SetSupressMemcardOperation__Fb(0);
    if (D_FE_00108ACD != 0) {
        D_FE_00108ACD = 0;
        return MEMCARDCLIENT_RequestAutoSave__Fib(D_FE_00108AD0, 0);
    }
    return 1;
}
