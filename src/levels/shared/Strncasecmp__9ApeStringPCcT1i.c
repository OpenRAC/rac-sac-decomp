/* Strncasecmp__9ApeStringPCcT1i -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares at most n characters of two strings without regard to case.
 * Returns -1 or 1 at the first differing character, otherwise 0.
 */

extern int ToLower__9ApeStringc(char c);

int Strncasecmp__9ApeStringPCcT1i(const char *a, const char *b, int n)
{
    int i = 0;

    while (*a != 0 || *b != 0) {
        int ca;

        if (i >= n) {
            break;
        }
        if (ToLower__9ApeStringc(*a) < ToLower__9ApeStringc(*b)) {
            return -1;
        }
        ca = ToLower__9ApeStringc(*a);
        if (ToLower__9ApeStringc(*b) < ca) {
            return 1;
        }
        b++;
        a++;
        i++;
    }
    return 0;
}
