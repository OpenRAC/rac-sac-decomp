/* TJZIP_OutputRaw__FPPUcPUcUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a raw run of bytes to a compressed output stream: a short run ORs its
 * length into the previous byte, a medium run writes a one-byte header, a long
 * run writes a zero marker and a 16-bit length, then the bytes are copied and
 * the output pointer is advanced.
 */

extern void *memcpy(void *dst, const void *src, unsigned int n);

void TJZIP_OutputRaw__FPPUcPUcUi(unsigned char **out, unsigned char *src, unsigned int n)
{
    if (n < 3) {
        (*out)[-2] |= n;
    } else if (n < 0x102) {
        *(*out) = n - 2;
        *out += 1;
    } else if (n <= 0xFFFF) {
        **out = 0;
        *out += 1;
        *(unsigned short *)*out = n;
        *out += 2;
    }
    memcpy(*out, src, n);
    *out += n;
}
