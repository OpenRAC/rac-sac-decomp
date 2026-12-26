/* func_FE_0412B0 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a token of a text into a buffer: without the quote and the opening bracket it may begin
 * with, and up to the next quote, the next closing bracket or the end of the text.
 * The quote that ends the token is stepped over like the first one, although neither the position
 * nor the length is used after it. The compiler removed these two steps. In the retail code they
 * only show in the way the loop is entered and in the comparison with the bracket, whose constant
 * is loaded again for every character.
 * The callers pass a flag that nothing reads.
 */

void func_FE_0412B0(const char *text, int length, char *out, int flag)
{
    if (*text == '"') {
        text++;
        length--;
    }
    if (*text == '[') {
        text++;
        length--;
    }
    while (length != 0) {
        unsigned char c = *text;

        if ((char)c == '"') {
            text++;
            length--;
            break;
        }
        if ((char)c == ']') {
            goto done;
        }
        *out++ = c;
        text++;
        length--;
    }
done:
    *out = 0;
}
