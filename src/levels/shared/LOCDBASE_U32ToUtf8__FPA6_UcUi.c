/* LOCDBASE_U32ToUtf8__FPA6_UcUi -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Encodes one character code as a zero-terminated UTF-8 sequence of one to six
 * bytes and returns its length, or 0 when the code is out of range.
 */

extern void *memset(void *dst, int value, unsigned int size);

int LOCDBASE_U32ToUtf8__FPA6_UcUi(unsigned char (*utf8)[6], unsigned int code)
{
    unsigned char *out = *utf8;
    int length;

    memset(out, 0, 7);
    length = 0;
    if (code < 0x80) {
        out[0] = code;
        length = 1;
    } else if (code >= 0x80 && code <= 0x7FF) {
        out[0] = (code >> 6) + 0xC0;
        out[1] = (code & 0x3F) + 0x80;
        length = 2;
    } else if (code >= 0x800 && code <= 0xFFFF) {
        out[0] = (code >> 12) + 0xE0;
        out[1] = ((code >> 6) & 0x3F) + 0x80;
        out[2] = (code & 0x3F) + 0x80;
        length = 3;
    } else if (code >= 0x10000 && code <= 0x1FFFFF) {
        out[0] = (code >> 18) + 0xF0;
        out[1] = ((code >> 12) & 0x3F) + 0x80;
        out[2] = ((code >> 6) & 0x3F) + 0x80;
        out[3] = (code & 0x3F) + 0x80;
        length = 4;
    } else if (code >= 0x200000 && code <= 0x3FFFFFF) {
        out[0] = (code >> 24) + 0xF8;
        out[1] = ((code >> 18) & 0x3F) + 0x80;
        out[2] = ((code >> 12) & 0x3F) + 0x80;
        out[3] = ((code >> 6) & 0x3F) + 0x80;
        out[4] = (code & 0x3F) + 0x80;
        length = 5;
    } else if (code >= 0x4000000 && code <= 0x7FFFFFFF) {
        out[0] = (code >> 30) + 0xFC;
        out[1] = ((code >> 24) & 0x3F) + 0x80;
        out[2] = ((code >> 18) & 0x3F) + 0x80;
        out[3] = ((code >> 12) & 0x3F) + 0x80;
        out[4] = ((code >> 6) & 0x3F) + 0x80;
        out[5] = (code & 0x3F) + 0x80;
        length = 6;
    }
    return length;
}
