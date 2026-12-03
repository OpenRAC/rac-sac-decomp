/* Compare two ranges of signed bytes in lexicographical order. */

int lexicographical_compare__H2ZPCScZPCSc_X01X01X11X11_b(
    const signed char *left, const signed char *leftEnd,
    const signed char *right, const signed char *rightEnd)
{
    if (left != leftEnd && right != rightEnd) {
        signed char current = *left;

        while (1) {
            if (current < *right)
                return 1;
            ++left;
            if (*right < current)
                return 0;
            ++right;
            if (left == leftEnd || right == rightEnd)
                break;
            current = *left;
        }
    }
    return left == leftEnd && right != rightEnd;
}
