/* func_L01_05E718 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a run of 0x28-byte records, collecting each one into a pair of
 * temporary bounds and merging them into the caller's bounds after every step.
 */

extern void func_L01_05EC60(void *a, void *b, void *record);
extern void MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(void *a, void *b, void *c, void *d, void *e, void *f);

void func_L01_05E718(void *a0, void *a1, char *first, int count)
{
    char tmp_a[16];
    char tmp_b[16];
    char *p;
    char *end;

    p = first;
    end = p + count * 0x28;
    if (p == end) {
        return;
    }
    func_L01_05EC60(a0, a1, p);
    p += 0x28;
    if (p == end) {
        return;
    }
    do {
        func_L01_05EC60(tmp_a, tmp_b, p);
        p += 0x28;
        MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(a0, a1, a0, a1, tmp_a, tmp_b);
    } while (p != end);
}
