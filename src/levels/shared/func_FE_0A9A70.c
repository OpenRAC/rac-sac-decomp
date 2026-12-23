/* func_FE_0A9A70 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes one allocator parameter; returns 1 when the value was accepted.
 */

#define M_TRIM_THRESHOLD (-1)
#define M_GRANULARITY (-2)
#define M_MMAP_THRESHOLD (-3)

typedef struct MallocParams {
    unsigned int magic;             /* 0x00 */
    unsigned int page_size;         /* 0x04 */
    unsigned int granularity;       /* 0x08 */
    unsigned int mmap_threshold;    /* 0x0C */
    unsigned int trim_threshold;    /* 0x10 */
    unsigned int default_mflags;    /* 0x14 */
} MallocParams;

extern MallocParams D_FE_00248488;
extern int func_FE_0A9A10(void);

int func_FE_0A9A70(int param, int value)
{
    unsigned int val = (unsigned int)value;

    func_FE_0A9A10();
    switch (param) {
    case M_TRIM_THRESHOLD:
        D_FE_00248488.trim_threshold = val;
        return 1;
    case M_GRANULARITY:
        if (val >= D_FE_00248488.page_size && (val & (val - 1)) == 0) {
            D_FE_00248488.granularity = val;
            return 1;
        }
        return 0;
    case M_MMAP_THRESHOLD:
        D_FE_00248488.mmap_threshold = val;
        return 1;
    default:
        return 0;
    }
}
