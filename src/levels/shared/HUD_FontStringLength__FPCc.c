/* HUD_FontStringLength__FPCc -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the bytes of a string up to its end. After a byte 0x95 the decoder
 * reports how many further bytes belong to the character.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0A97F8.c.
 */

extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(unsigned char *, int *);

int HUD_FontStringLength__FPCc(char *text)
{
    int length;
    int extra;
    if (!text) return 0;
    length = 0;
    while (text[length]) {
        if (((unsigned char)text[length] ^ 0x95) == 0) {
            ++length;
            extra = 0;
            LOCDBASE_Utf8ToU32__FPA6_UcPUi((unsigned char *)(text + length), &extra);
            length += extra;
        } else {
            ++length;
        }
    }
    return length;
}
