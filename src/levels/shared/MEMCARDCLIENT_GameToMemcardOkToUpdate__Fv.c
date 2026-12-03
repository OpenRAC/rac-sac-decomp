/* Allow the active memory card client to update while busy. */

struct MemcardClient {
    unsigned char prefix[0x114];
    unsigned char updateAllowed;
};

extern struct MemcardClient *D_FE_108AC8;
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);

void MEMCARDCLIENT_GameToMemcardOkToUpdate__Fv(void)
{
    if (D_FE_108AC8 && MEMCARDCLIENT_MemcardIsBusy__Fb(0))
        D_FE_108AC8->updateAllowed = 1;
}
