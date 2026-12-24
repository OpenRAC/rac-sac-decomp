/* Strcspn__9ApeStringPCcT1 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the length of the leading run of the first string that contains
 * no character from the second string.
 */

extern int Strlen__9ApeStringPCc(const char *s);

int Strcspn__9ApeStringPCcT1(const char *s, const char *reject)
{
    int len;
    int rejectLen;
    int i;
    int j;
    int found;

    len = Strlen__9ApeStringPCc(s);
    rejectLen = Strlen__9ApeStringPCc(reject);
    for (i = 0; i < len; i++) {
        found = 0;
        for (j = 0; j < rejectLen; j++) {
            if (s[i] == reject[j]) {
                found = 1;
            }
        }
        if (!found) {
            return i;
        }
    }
    return i;
}
