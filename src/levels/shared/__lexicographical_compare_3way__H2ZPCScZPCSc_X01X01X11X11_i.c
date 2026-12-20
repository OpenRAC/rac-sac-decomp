/* __lexicographical_compare_3way__H2ZPCScZPCSc_X01X01X11X11_i -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Three-way lexicographical comparison of two signed byte ranges.
 */

int __lexicographical_compare_3way__H2ZPCScZPCSc_X01X01X11X11_i(
    const signed char *first1, const signed char *last1,
    const signed char *first2, const signed char *last2)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2)
            return -1;
        if (*first2 < *first1)
            return 1;
        ++first1;
        ++first2;
    }
    if (first2 == last2) {
        return !(first1 == last1);
    } else {
        return -1;
    }
}
