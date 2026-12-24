/* func_FE_0410C8 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the length of the token at the start of a line. White space and the
 * comment sign end it, except between quotes.
 */

int func_FE_0410C8(const char *line)
{
    int length = 0;
    int quoted = 0;

    if (*line == '"') {
        line++;
        length = 1;
        quoted = 1;
    }
    for (; *line != '\0' && *line != '\n'; line++) {
        if (!quoted) {
            if (*line == '\t' || *line == ' ' || *line == '#')
                break;
        }
        length++;
        if (*line == '"')
            quoted = 0;
    }
    return length;
}
