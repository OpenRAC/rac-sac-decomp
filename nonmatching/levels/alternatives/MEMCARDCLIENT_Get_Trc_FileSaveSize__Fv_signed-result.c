/* FE.REL 0x066ED0, gnu-ee-20261015:-O2 -G0.
 * The signed result links to 24 bytes, with its first mismatch at
 * 0x066ED2. The unsigned sentinel form matches all measured placements.
 */

/* Return the save size when a memory card client is active. */

struct MemcardClient;
extern struct MemcardClient *D_FE_108AC8;

int MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv(void)
{
    int size = -1;

    if (D_FE_108AC8)
        size = 0x1A0;
    return size;
}
