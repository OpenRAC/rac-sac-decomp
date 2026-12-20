/* func_L01_05F400 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a key/index table from a global record, sorts it, and writes the
 * sorted indices back into the record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_096798.c.
 */

struct g7_entry {
    int key;
    char rest[0x28];
};

struct g7_state {
    char pad0[0x3C];
    struct g7_entry entries[256];
    unsigned int count;
    unsigned short idx[512];
    char pad1[9];
    unsigned char flag;
};

extern struct g7_state D_L01_003223D0;
extern void qsort(void *base, unsigned int n, unsigned int size,
                  int (*cmp)(const void *, const void *));
extern int D_L01_0005F3C0(const void *a, const void *b);

void func_L01_05F400(void)
{
    int buf[512];
    unsigned int i;
    unsigned int j;
    unsigned int n1;
    unsigned int n2;

    n1 = D_L01_003223D0.count;
    for (i = 0; i != n1; i++) {
        buf[i * 2] = D_L01_003223D0.entries[i].key;
        buf[i * 2 + 1] = (int)i;
    }
    qsort(buf, D_L01_003223D0.count, 8, D_L01_0005F3C0);
    n2 = D_L01_003223D0.count;
    for (j = 0; j != n2; j++)
        D_L01_003223D0.idx[j] = (unsigned short)buf[j * 2 + 1];
    D_L01_003223D0.flag = 0;
}
