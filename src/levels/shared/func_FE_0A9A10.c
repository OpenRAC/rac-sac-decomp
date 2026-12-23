/* func_FE_0A9A10 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the allocator parameters (thresholds, flags, magic, page size and
 * granularity) the first time it is called.
 */

typedef struct MallocParams {
    unsigned int magic;             /* 0x00 */
    unsigned int page_size;         /* 0x04 */
    unsigned int granularity;       /* 0x08 */
    unsigned int mmap_threshold;    /* 0x0C */
    unsigned int trim_threshold;    /* 0x10 */
    unsigned int default_mflags;    /* 0x14 */
} MallocParams;

extern MallocParams D_FE_00248488;
extern unsigned int D_FE_00248654;

int func_FE_0A9A10(void)
{
    if (D_FE_00248488.page_size == 0) {
        unsigned int s;

        D_FE_00248488.mmap_threshold = 0xFFFFFFFF;
        D_FE_00248488.trim_threshold = 0x200000;
        D_FE_00248488.default_mflags = 4;
        s = 0x58585858;
        if (D_FE_00248488.magic == 0) {
            D_FE_00248488.magic = s;
            D_FE_00248654 = D_FE_00248488.default_mflags;
        }
        D_FE_00248488.page_size = 0x1000;
        D_FE_00248488.granularity = 0x10000;
    }
    return 0;
}
