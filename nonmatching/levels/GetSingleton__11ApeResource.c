/* GetSingleton__11ApeResource -- 128 bytes. FE.REL 0x0EA898 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x34; 6 of 32 words differ.
 * Only the order inside the initialization block differs: the attempt loads
 * the capacity argument before the count and capacity stores, whereas
 * retail does the count store first and loads the argument later,
 * interleaving the field stores and argument setup differently. Mismatch
 * class is instruction scheduling.
 *
 * Returns the shared resource-list singleton, constructing it on first use:
 * sets its fields, calls the array creation routine with a capacity of
 * 0x200, marks it initialized and registers a destructor with atexit.
 *
 * Reopen with the field initializations written in a different order or as
 * a single aggregate-style reset, or after seeing the original array type
 * layout so the zeroing of the first fields matches the way retail
 * interleaves them.
 */
struct ApeResArray {
    void *items;                 /* 0x00 */
    unsigned short count;        /* 0x04 */
    unsigned short capacity;     /* 0x06 */
    unsigned int flags;          /* 0x08 */
    unsigned short element_size; /* 0x0C */
    void *allocator;             /* 0x10 */
};

extern int D_FE_00226FB8;
extern unsigned char D_FE_00099D48[];
extern struct ApeResArray _Q211ApeResource29GetSingleton__11ApeResource_0_singleton
    __asm__("_Q211ApeResource29GetSingleton__11ApeResource.0$singleton");
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(struct ApeResArray *array,
                                                     unsigned int capacity,
                                                     void *allocator,
                                                     int clear);
extern int atexit(void (*fn)(void));

struct ApeResArray *GetSingleton__11ApeResource(void)
{
    if (D_FE_00226FB8 == 0) {
        _Q211ApeResource29GetSingleton__11ApeResource_0_singleton.element_size = 4;
        _Q211ApeResource29GetSingleton__11ApeResource_0_singleton.items = 0;
        _Q211ApeResource29GetSingleton__11ApeResource_0_singleton.count = 0;
        _Q211ApeResource29GetSingleton__11ApeResource_0_singleton.capacity = 0;
        _Q211ApeResource29GetSingleton__11ApeResource_0_singleton.flags = 0;
        _Q211ApeResource29GetSingleton__11ApeResource_0_singleton.allocator = 0;
        Create__12ApeArrayBaseUiP12ApeAllocatorb(&_Q211ApeResource29GetSingleton__11ApeResource_0_singleton, 0x200, 0, 0);
        D_FE_00226FB8 = 1;
        atexit((void (*)(void))D_FE_00099D48);
    }
    return &_Q211ApeResource29GetSingleton__11ApeResource_0_singleton;
}
