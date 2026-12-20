/* LOCDBASE_Utf8ToU32__FPA6_UcPUi -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_132060.c (commit 3470a58cb).
 */

int LOCDBASE_Utf8ToU32__FPA6_UcPUi(unsigned char *text, int *used)
{
    int length = 0;
    unsigned int value = 0;
    unsigned int lead = text[0];

    if (lead < 0x7f) {
        value = lead;
        length = 1;
    } else if ((unsigned char)(lead - 0xc0) < 0x20) {
        unsigned int p2 = (lead << 6) - 0x3080;
        value = p2 + text[1];
        length = 2;
    } else if ((unsigned char)(lead - 0xe0) < 0x10) {
        unsigned int a = (lead - 0xe0) << 12;
        a += ((unsigned int)text[1] - 0x80) << 6;
        a -= 0x80;
        value = a + text[2];
        length = 3;
    } else if ((unsigned char)(lead - 0xf0) < 8) {
        unsigned int b = (lead - 0xf0) << 18;
        b += ((unsigned int)text[1] - 0x80) << 12;
        b += ((unsigned int)text[2] - 0x80) << 6;
        b -= 0x80;
        value = b + text[3];
        length = 4;
    } else if ((unsigned char)(lead - 0xf8) < 4) {
        unsigned int c = (lead - 0xf8) << 24;
        c += ((unsigned int)text[1] - 0x80) << 18;
        c += ((unsigned int)text[2] - 0x80) << 12;
        c += ((unsigned int)text[3] - 0x80) << 6;
        c -= 0x80;
        value = c + text[4];
        length = 5;
    } else if ((unsigned char)(lead - 0xfc) < 2) {
        unsigned int d = lead << 30;
        d += ((unsigned int)text[1] - 0x80) << 24;
        d += ((unsigned int)text[2] - 0x80) << 18;
        d += ((unsigned int)text[3] - 0x80) << 12;
        d += ((unsigned int)text[4] - 0x80) << 6;
        d -= 0x80;
        value = d + text[5];
        length = 6;
    }

    if (used != 0)
        *used = length;
    return value;
}
