/* MEMCARDCLIENT_RequestListLoad__FUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a memory-card list-load request when the client is idle and a request
 * id is available; records the request kind and id in the client block.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1334B8.c.
 */
extern char *D_FE_00108AC8;

extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int);
extern unsigned int MEMCARDCLIENT_GetNextRequestId__Fv(void);
extern void MEMCARDCLIENT_SetDisplayLanguage__FUi(unsigned int);

int MEMCARDCLIENT_RequestListLoad__FUi(unsigned int arg)
{
    unsigned int id;

    if (!D_FE_00108AC8) {
        return 0;
    }
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
        return 0;
    }
    id = MEMCARDCLIENT_GetNextRequestId__Fv();
    if (id == 0xFFFFFFFFu) {
        return 0;
    }
    MEMCARDCLIENT_SetDisplayLanguage__FUi(arg);
    *(int *)(D_FE_00108AC8 + 4) = 6;
    *(int *)(D_FE_00108AC8 + 0xC) = id;
    return 1;
}
