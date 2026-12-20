/* MEMCARDCLIENT_RequestExamineLastSavedTime__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a memory card examine request (type 0xD) on the active client
 * slot when the client exists, the card is idle and a request id is available.
 */

extern char *D_FE_00108AC8;
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern unsigned int MEMCARDCLIENT_GetNextRequestId__Fv(void);

int MEMCARDCLIENT_RequestExamineLastSavedTime__Fv(void)
{
    unsigned int id;

    if (D_FE_00108AC8 == 0) {
        return 0;
    }
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(1) != 0) {
        return 0;
    }
    id = MEMCARDCLIENT_GetNextRequestId__Fv();
    if (id == 0xFFFFFFFFu) {
        return 0;
    }
    *(int *)(D_FE_00108AC8 + 4) = 0xD;
    *(int *)(D_FE_00108AC8 + 0xC) = id;
    return 1;
}
