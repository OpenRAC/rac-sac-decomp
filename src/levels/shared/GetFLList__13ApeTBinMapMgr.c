/* GetFLList__13ApeTBinMapMgr -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetFLList__14ApeFreeListMgr.c.
 *
 * Returns the shared bin-map free-list array, creating and configuring it on the
 * first call and registering its teardown with atexit.
 */

struct ApeFreeListArray {
    int field_00;        /* 0x00 */
    short field_04;      /* 0x04 */
    short field_06;      /* 0x06 */
    int field_08;        /* 0x08 */
    short field_0C;      /* 0x0C */
    char pad_0E[2];
    int field_10;        /* 0x10 */
};

extern struct ApeFreeListArray D_FE_00226FD8;
extern int D_FE_00226FEC;
extern void D_FE_0009AEE8(void);
extern void *GetDefaultAllocator__12ApeAllocator(void);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(struct ApeFreeListArray *self,
                                                     unsigned int capacity,
                                                     void *allocator,
                                                     int flag);
extern int atexit(void (*)(void));

struct ApeFreeListArray *GetFLList__13ApeTBinMapMgr(void)
{
    if (D_FE_00226FEC == 0) {
        void *allocator = GetDefaultAllocator__12ApeAllocator();

        D_FE_00226FD8.field_0C = 4;
        D_FE_00226FD8.field_00 = 0;
        D_FE_00226FD8.field_04 = 0;
        D_FE_00226FD8.field_06 = 0;
        D_FE_00226FD8.field_08 = 0;
        D_FE_00226FD8.field_10 = 0;
        Create__12ApeArrayBaseUiP12ApeAllocatorb(&D_FE_00226FD8, 0x40, allocator, 0);
        D_FE_00226FEC = 1;
        atexit(D_FE_0009AEE8);
    }
    return &D_FE_00226FD8;
}
