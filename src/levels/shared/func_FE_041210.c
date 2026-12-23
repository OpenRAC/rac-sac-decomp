/* func_FE_041210 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a string up to its first colon, then ends the copy; the last byte
 * of the full length is cleared as well.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/FRONTEND_01CA60.c.
 */

extern unsigned int strlen(const char *s);

void func_FE_041210(char *src, char *dst)
{
    unsigned int len;
    unsigned int i;

    len = strlen(src);
    i = 0;
    while (i < len && src[i] != 0) {
        if (src[i] == ':') {
            dst[i] = 0;
            break;
        }
        dst[i] = src[i];
        i++;
    }
    dst[len - 1] = 0;
}
