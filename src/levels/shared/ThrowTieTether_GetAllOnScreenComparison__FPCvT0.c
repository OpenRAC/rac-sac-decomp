/* ThrowTieTether_GetAllOnScreenComparison__FPCvT0 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sort comparison that puts the entries with the larger key first.
 */
typedef struct {
    void *moby;     /* 0x00 */
    float key;      /* 0x04 */
} OnScreenEntry;

int ThrowTieTether_GetAllOnScreenComparison__FPCvT0(const void *left, const void *right)
{
    float a = ((const OnScreenEntry *)left)->key;
    float b = ((const OnScreenEntry *)right)->key;

    if (a > b)
        return -1;
    if (a < b)
        return 1;
    return 0;
}
