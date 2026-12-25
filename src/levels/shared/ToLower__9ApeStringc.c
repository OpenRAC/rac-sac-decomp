/* ToLower__9ApeStringc -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts an upper-case letter to lower case; any other character is
 * returned unchanged.
 */

char ToLower__9ApeStringc(char c)
{
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}
