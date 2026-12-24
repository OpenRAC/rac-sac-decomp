/* func_00175010 -- 516 bytes.
 *
 * A function of the boot executable at 0x00175010; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Applies one relocation of a loaded module to the word or halfword at the
 * given address: a full word, a jump target, the upper or lower half of an
 * address, or one of five immediate fields with other widths. Type 0 changes
 * nothing. Returns 1, or 0 for an unknown type and when types 4 to 6 find a
 * break instruction at the address.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9AE08.c.
 */

int func_00175010(void *site, unsigned int type, unsigned int value)
{
    unsigned int *word = site;
    unsigned short *half = site;

    switch (type) {
    case 2:
        *word = value;
        break;
    case 4:
        if ((*word & 0xfc00003fU) == 13)
            return 0;
        *word = (*word & 0xfc000000U) | ((value >> 2) & 0x03ffffffU);
        break;
    case 5:
        if ((*word & 0xfc00003fU) == 13)
            return 0;
        *half = (value + 0x8000U) >> 16;
        break;
    case 6:
        if ((*word & 0xfc00003fU) == 13)
            return 0;
        /* Fall through. */
    case 1:
        *half = value;
        break;
    case 119:
        *word = (*word & 0xffe0003fU) | ((value << 3) & 0x001fffc0U);
        break;
    case 120:
        *word = (*word & 0xfffff800U)
              | (((value - (unsigned int)site) >> 3) & 0x7ffU);
        break;
    case 121:
        *word = (*word & 0x8000000fU) | (value & 0x7ffffff0U);
        break;
    case 122:
        value >>= 4;
        *word = (*word & 0xfffff800U) | (value & 0x7ffU);
        break;
    case 123:
        value >>= 3;
        *word = (*word & 0xfe1ff800U)
              | (value & 0x7ffU) | ((value & 0x7800U) << 10);
        break;
    case 0:
        break;
    default:
        return 0;
    }
    return 1;
}
