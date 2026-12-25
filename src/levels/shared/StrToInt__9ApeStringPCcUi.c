/* StrToInt__9ApeStringPCcUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a string to an integer in the given base. The end position that strtol
 * reports is not read.
 */

extern long strtol(const char *str, char **end, int base);

int StrToInt__9ApeStringPCcUi(const char *str, unsigned int base)
{
    char *end;

    return strtol(str, &end, base);
}
