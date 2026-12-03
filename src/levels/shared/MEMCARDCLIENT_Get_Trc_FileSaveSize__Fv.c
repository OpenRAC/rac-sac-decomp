/* Return the save size when a memory card client is active. */

struct MemcardClient;
extern struct MemcardClient *D_FE_108AC8;

unsigned int MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv(void)
{
    unsigned int size = 0xFFFFFFFFU;

    if (D_FE_108AC8)
        size = 0x1A0;
    return size;
}
