/* Skip leading ASCII spaces and tabs. */

const char *func_FE_041088(const char *cursor)
{
    char current = *cursor;

    while (current == '\t' || current == ' ') {
        ++cursor;
        current = *cursor;
    }
    return cursor;
}
