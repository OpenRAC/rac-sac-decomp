/* Ps2BinkRelease__8AglMovie -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference to the Bink player; the last release shuts down the
 * IOP side, frees its IOP heap block and releases the volatile memory.
 */

extern unsigned char _8AglMovie$s_binkActive;
extern void *_8AglMovie$s_iop_addr;

extern void RAD_IOPShutDown(void);
extern int sceSifFreeIopHeap(void *addr);
extern void apePs2MemReleaseVolatile__Fv(void);

void Ps2BinkRelease__8AglMovie(void)
{
    if (--_8AglMovie$s_binkActive == 0) {
        RAD_IOPShutDown();
        sceSifFreeIopHeap(_8AglMovie$s_iop_addr);
        _8AglMovie$s_iop_addr = 0;
        apePs2MemReleaseVolatile__Fv();
    }
}
