/* TJZIP_OutputCode__FPPUcUiUi -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes one back reference (distance code and match length) to the packed
 * stream, in the shortest of the five encodings that can hold it.
 */

void TJZIP_OutputCode__FPPUcUiUi(unsigned char **out, unsigned int code, unsigned int length)
{
    if (code < 0x400 && length < 10) {
        **out = ((length - 4) << 5) | ((code & 0x300) >> 6);
        *out += 1;
        **out = code;
        *out += 1;
    } else if (code < 0x4000 && length < 0x24) {
        **out = (length - 4) | 0xC0;
        *out += 1;
        **out = (code >> 6) & 0xFC;
        *out += 1;
        **out = code;
        *out += 1;
    } else if (code <= 0x7FFF) {
        if (length < 0x13) {
            unsigned int head = (length - 3) | 0xE0;

            **out = ((code & 0x4000) >> 10) | head;
            *out += 1;
            **out = (code & 0x3F00) >> 6;
            *out += 1;
            **out = code;
            *out += 1;
        } else if (length < 0x112) {
            **out = ((code & 0x4000) >> 10) | 0xE0;
            *out += 1;
            **out = length - 0x12;
            *out += 1;
            **out = (code & 0x3F00) >> 6;
            *out += 1;
            **out = code;
            *out += 1;
        } else if (length <= 0xFFFF) {
            **out = ((code & 0x4000) >> 10) | 0xE0;
            *out += 1;
            **out = 0;
            *out += 1;
            **out = length >> 8;
            *out += 1;
            **out = length;
            *out += 1;
            **out = (code & 0x3F00) >> 6;
            *out += 1;
            **out = code;
            *out += 1;
        }
    }
}
