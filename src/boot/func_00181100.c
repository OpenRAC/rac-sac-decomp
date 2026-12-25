/* func_00181100 -- 88 bytes.
 *
 * A function of the boot executable at 0x00181100; its placement is
 * listed in config/boot/bodies.tsv.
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

extern int *D_0028ACE8;
extern int *D_0028ACEC;
extern int *D_0028ACF0;
extern int D_001CD8E8;
extern int func_00190D90(int);

void func_00181100(void *reply)
{
    struct CardInfoReply *info = (struct CardInfoReply *)((unsigned int)reply | 0x20000000);

    if (D_0028ACE8 != 0)
        *D_0028ACE8 = info->type;
    if (D_0028ACEC != 0)
        *D_0028ACEC = info->free_clusters;
    if (D_0028ACF0 != 0)
        *D_0028ACF0 = info->formatted;
    func_00190D90(D_001CD8E8);
}
