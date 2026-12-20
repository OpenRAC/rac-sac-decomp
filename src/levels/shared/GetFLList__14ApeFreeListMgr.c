/* GetFLList__14ApeFreeListMgr -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the shared free-list array, creating and configuring it on the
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

extern struct ApeFreeListArray D_FE_00226FC0;
extern int D_FE_00226FD4;
extern void D_FE_0009A690(void);
extern void *GetDefaultAllocator__12ApeAllocator(void);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(struct ApeFreeListArray *self,
                                                     unsigned int capacity,
                                                     void *allocator,
                                                     int flag);
extern int atexit(void (*)(void));

struct ApeFreeListArray *GetFLList__14ApeFreeListMgr(void)
{
    if (D_FE_00226FD4 == 0) {
        void *allocator = GetDefaultAllocator__12ApeAllocator();

        D_FE_00226FC0.field_0C = 4;
        D_FE_00226FC0.field_00 = 0;
        D_FE_00226FC0.field_04 = 0;
        D_FE_00226FC0.field_06 = 0;
        D_FE_00226FC0.field_08 = 0;
        D_FE_00226FC0.field_10 = 0;
        Create__12ApeArrayBaseUiP12ApeAllocatorb(&D_FE_00226FC0, 0x40, allocator, 0);
        D_FE_00226FD4 = 1;
        atexit(D_FE_0009A690);
    }
    return &D_FE_00226FC0;
}
