/* hangul_to_jamo__FUsPUc -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a Korean character into its parts and stores those that are drawn: the first consonant,
 * the vowel and the last consonant. Returns the shape number that tells how the parts are laid
 * out, or zero when the character is not Korean.
 */

extern unsigned char jamo_c1[];
extern unsigned char jamo_v[];
extern unsigned char jamo_c2[];
extern int hangul_shape[][2];

int hangul_to_jamo__FUsPUc(unsigned short character, unsigned char *jamo)
{
    unsigned short index;

    if ((unsigned short)(character - 0xD7AC) < 0x2C) {
        character = (character & 0xFF) << 8;
    }
    if (character >= 0x3131 && character < 0x3164) {
        *jamo = character;
        return 1;
    }
    index = character - 0xAC00;
    if (index < 0x2BA4) {
        unsigned int rest = index / 28;
        unsigned int last = index % 28;
        signed char vowel;
        unsigned char c1;
        unsigned char v;
        unsigned char c2;
        unsigned char *out;

        c2 = jamo_c2[last];
        vowel = rest % 21;
        v = jamo_v[vowel];
        rest /= 21;
        c1 = jamo_c1[rest];
        out = jamo;
        if (c1 != 0xFF) {
            *out++ = c1;
        }
        if (v != 0xFF) {
            *out++ = v;
        }
        if (c2 != 0xFF) {
            *out++ = c2;
        }
        switch (out - jamo) {
        case 1:
            return 1;
        case 2:
            return hangul_shape[vowel][0];
        case 3:
            return hangul_shape[vowel][1];
        }
        return 0;
    }
    return 0;
}
