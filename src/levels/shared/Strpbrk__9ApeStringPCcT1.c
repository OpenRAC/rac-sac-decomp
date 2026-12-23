/* Strpbrk__9ApeStringPCcT1 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * ApeString::Strpbrk, a static search that returns the first character of
 * the first string which also occurs in the second string, or NULL.
 */

extern unsigned int Strlen__9ApeStringPCc(const char *s);

const char *Strpbrk__9ApeStringPCcT1(const char *s1, const char *s2)
{
    int len1;
    int i;
    int len2;
    int j;

    len1 = Strlen__9ApeStringPCc(s1);
    len2 = Strlen__9ApeStringPCc(s2);
    for (i = 0; i < len1; i++) {
        for (j = 0; j < len2; j++) {
            if (s1[i] == s2[j]) {
                return &s1[i];
            }
        }
    }
    return 0;
}
