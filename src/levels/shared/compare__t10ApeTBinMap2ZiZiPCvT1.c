/* compare__t10ApeTBinMap2ZiZiPCvT1 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares the signed keys stored at the start of the two entries.
 */

int compare__t10ApeTBinMap2ZiZiPCvT1(const void *left, const void *right)
{
    int first = *(const int *)left;
    int second = *(const int *)right;

    return first > second ? 1 : first < second ? -1 : 0;
}
