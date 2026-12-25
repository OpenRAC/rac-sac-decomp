/* MEMCARDCLIENT_QueueAutoSavesFromNowOn__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts queueing auto saves, suppresses memory card operations and calls
 * MEMCARDCLIENT_WaitAndSync, whose result is dropped; returns whether queueing
 * was off before.
 */

extern unsigned char D_FE_00108ACC;

extern void MEMCARDCLIENT_SetSupressMemcardOperation__Fb(int suppress);
extern int MEMCARDCLIENT_WaitAndSync__Fv(void);

int MEMCARDCLIENT_QueueAutoSavesFromNowOn__Fv(void)
{
    int wasOff = D_FE_00108ACC ^ 1;

    D_FE_00108ACC = 1;
    MEMCARDCLIENT_SetSupressMemcardOperation__Fb(1);
    MEMCARDCLIENT_WaitAndSync__Fv();
    return wasOff;
}
