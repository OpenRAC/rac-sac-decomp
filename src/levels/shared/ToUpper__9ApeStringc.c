/* ToUpper__9ApeStringc -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a lower-case letter to upper case; any other character is
 * returned unchanged.
 */

char ToUpper__9ApeStringc(char c)
{
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    }
    return c;
}
