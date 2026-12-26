/* func_L01_029CE8 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Comparison of two pairs for the sort, by their second number: the smallest one comes
 * first.
 */

typedef struct SortPair {
    int item;                               /* 0x00 */
    float key;                              /* 0x04 */
} SortPair;

int func_L01_029CE8(const SortPair *first, const SortPair *second)
{
    SortPair a = *first;
    SortPair b = *second;

    if (a.key < b.key) {
        return -1;
    }
    if (a.key > b.key) {
        return 1;
    }
    return 0;
}
