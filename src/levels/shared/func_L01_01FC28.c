/* func_L01_01FC28 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a 64-byte record into the destination block, its scalar fields and
 * its trailing byte, then copies the linked payload when one is present.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_019160.c.
 */

typedef struct {
    float f[16];
} Block;

typedef struct {
    Block b;                        /* 0x00 */
    void *link;                     /* 0x40 */
    int a;                          /* 0x44 */
    int second;                     /* 0x48 */
    unsigned char c;                /* 0x4C */
    char pad_4d;                    /* 0x4D */
    unsigned char e;                /* 0x4E */
} Row;

typedef struct {
    Block b;                        /* 0x00 */
    void *info;                     /* 0x40 */
    char pad_44;                    /* 0x44 */
    unsigned char flag;             /* 0x45 */
    char pad_46[0x54 - 0x46];       /* 0x46 */
    void *other;                    /* 0x54 */
    char pad_58[0x5C - 0x58];       /* 0x58 */
    int x;                          /* 0x5C */
    char pad_60[0x64 - 0x60];       /* 0x60 */
    int y;                          /* 0x64 */
    char pad_68[0x7B - 0x68];       /* 0x68 */
    unsigned char e;                /* 0x7B */
} Dest;

typedef struct {
    char pad_00[0x38];              /* 0x00 */
    int size;                       /* 0x38 */
} Thing;

void *memcpy(void *dst, void *src, int size);

void func_L01_01FC28(Dest *dst, Row *row)
{
    dst->b = row->b;
    dst->x = row->a;
    dst->y = row->second;
    dst->flag = row->c;
    dst->e = row->e;
    if (row->link)
        memcpy(dst->other, row->link, ((Thing *)dst->info)->size);
}
