/* func_FE_0D1E60 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a memory card information command. Copies the card type, the free clusters
 * and the format state from the reply, read through the uncached address, to the
 * places the caller of the command asked for and signals the semaphore that the
 * wait function of the library waits for.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC45A0.c.
 */

struct CardInfoReply {
    int type;
    int free_clusters;
    unsigned char reserved_08[0x88];
    int formatted;
};

extern int *D_FE_002522E8;
extern int *D_FE_002522EC;
extern int *D_FE_002522F0;
extern int D_FE_0010A908;
extern int iSignalSema(int);

void func_FE_0D1E60(void *reply)
{
    struct CardInfoReply *info = (struct CardInfoReply *)((unsigned int)reply | 0x20000000);

    if (D_FE_002522E8 != 0)
        *D_FE_002522E8 = info->type;
    if (D_FE_002522EC != 0)
        *D_FE_002522EC = info->free_clusters;
    if (D_FE_002522F0 != 0)
        *D_FE_002522F0 = info->formatted;
    iSignalSema(D_FE_0010A908);
}
