/* func_0019CCD0 -- 500 bytes.
 *
 * Fills the address translation table of the processor for a console with 32 MB: the kernel
 * entries and the default entries, which stay fixed, then the extended entries, and makes
 * the other entries of the 48 empty. It prints the ranges and ends the program when a range
 * does not fit. Returns the number of the first empty entry times 8192.
 *
 * FIXED REGISTER: the retail code keeps the number of the entry, and in the last loop the
 * result, in $t9 across ten calls without a save, as only a variable bound to that register
 * gives. This is the only source with such a variable; docs/system-blocks.md has the evidence.
 */

#define TLB_ENTRIES 48

typedef struct TlbEntry {
    unsigned int page_mask;
    unsigned int entry_hi;
    unsigned int entry_lo0;
    unsigned int entry_lo1;
} TlbEntry;

typedef struct TlbInfo {
    int kernel_count;
    int default_count;
    int extended_count;
    int wired;
    TlbEntry *kernel_entries;
    TlbEntry *default_entries;
    TlbEntry *extended_entries;
} TlbInfo;

extern TlbInfo D_001D17B8;
extern const char D_00205B58[]; /* "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n" */
extern const char D_00205B90[]; /* "# TLB over flow (1)" */
extern const char D_00205BA8[]; /* "# TLB over flow (2)" */
extern const char D_00205BC0[]; /* "# TLB over flow (3)" */

extern void func_00193890(const char *format, ...);
extern void func_0019ABA8(int status);
extern int func_0019CBF0(int index, unsigned int page_mask, unsigned int entry_hi,
                         unsigned int entry_lo0, unsigned int entry_lo1);

/* Sets the number of fixed entries, the system control register Wired. */
static __inline__ void EeSetWired(unsigned int value)
{
    __asm__ __volatile__("mtc0 %z0,$6" : : "rJ"(value));
}

static __inline__ void EeSyncP(void)
{
    __asm__ __volatile__("sync.p");
}

int func_0019CCD0(void)
{
    register int index __asm__("$25");
    int end;
    int empty;
    unsigned int address;
    TlbEntry *entry;

    func_00193890(D_00205B58, D_001D17B8.kernel_count - 1, D_001D17B8.kernel_count,
                  D_001D17B8.kernel_count + D_001D17B8.default_count - 1,
                  D_001D17B8.kernel_count + D_001D17B8.default_count,
                  D_001D17B8.kernel_count + D_001D17B8.default_count +
                      D_001D17B8.extended_count - 1);
    EeSetWired(0);
    EeSyncP();
    index = 0;
    end = D_001D17B8.kernel_count;
    if (end > TLB_ENTRIES) {
        func_00193890(D_00205B90);
        func_0019ABA8(1);
    }
    for (entry = D_001D17B8.kernel_entries; index < end; index++, entry++)
        func_0019CBF0(index, entry->page_mask, entry->entry_hi, entry->entry_lo0,
                      entry->entry_lo1);
    end = index + D_001D17B8.default_count;
    if (end > TLB_ENTRIES) {
        func_00193890(D_00205BA8);
        func_0019ABA8(1);
    }
    for (entry = D_001D17B8.default_entries; index < end; index++, entry++)
        func_0019CBF0(index, entry->page_mask, entry->entry_hi, entry->entry_lo0,
                      entry->entry_lo1);
    D_001D17B8.wired = index;
    EeSetWired(index);
    EeSyncP();
    if (D_001D17B8.extended_count > 0) {
        end = index + D_001D17B8.extended_count;
        if (end > TLB_ENTRIES) {
            func_00193890(D_00205BC0);
            func_0019ABA8(1);
        }
        for (entry = D_001D17B8.extended_entries; index < end; index++, entry++)
            func_0019CBF0(index, entry->page_mask, entry->entry_hi, entry->entry_lo0,
                          entry->entry_lo1);
    }
    empty = index;
    index <<= 13;
    if (empty < TLB_ENTRIES) {
        address = index + 0xE0000000;
        do {
            func_0019CBF0(empty, 0, address, 0, 0);
            empty++;
            address += 0x2000;
        } while (empty < TLB_ENTRIES);
    }
    return index;
}
