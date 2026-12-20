/* TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc -- 508 bytes. FE.REL 0x040920 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xD6; 2 of 127 words differ.
 * Only the address of the CRC signature table differs: the compiled code
 * builds the high part and the sum in one temporary register, while retail
 * uses the register that held an earlier argument address. All other words
 * match. Mismatch class: register allocation.
 *
 * Decompresses a TJZIP stream: parses raw data blocks and dictionary codes,
 * copies bytes to the destination while updating a CRC, installs the read
 * callback, and returns the decompressed length, or 0 if the source and
 * destination cursors cross.
 *
 * Reopen with the table base loaded into a local pointer before the copy
 * loop (or the CRC step moved into a small helper) so the table address
 * lands in a different register class, since retail's register choice
 * suggests the address is formed where the argument register is already
 * free.
 */
typedef unsigned char u8;

extern u8 *(*g_pCallback)(u8 *lim);
extern u8 *g_pCallbackAt;
extern unsigned g_signatureTable[];

extern unsigned TJZIP_ParseDictionaryCode__FPPUcT0PUi(u8 **src, u8 **dst, unsigned *crc);
extern void TJZIP_ParseRawDataBlock__FPPUcT0PUi(u8 **src, u8 **dst, unsigned *crc);
extern int abs(int);

unsigned TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(u8 *src, u8 *dst, unsigned srcLen,
    unsigned *crc, u8 *callbackAt, u8 *(*callback)(u8 *))
{
    u8 *srcStart;
    u8 *dstStart;
    int backwards;
    unsigned n;
    unsigned i;
    u8 *q;

    srcStart = src;
    dstStart = dst;
    backwards = src < dst;
    *crc = 0;
    g_pCallbackAt = callbackAt;
    g_pCallback = callback;
    TJZIP_ParseRawDataBlock__FPPUcT0PUi(&src, &dst, crc);
    while ((unsigned)abs(src - srcStart) < srcLen) {
        n = TJZIP_ParseDictionaryCode__FPPUcT0PUi(&src, &dst, crc);
        if (n != 3 && (unsigned)abs(src - srcStart) < srcLen) {
            if (n != 0) {
                for (i = 0; i < n; i++) {
                    *dst = *src;
                    *crc = (*crc >> 8) ^ g_signatureTable[*src ^ (*crc & 0xFF)];
                    src++;
                    q = src;
                    if (g_pCallback != 0) {
                        if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
                            g_pCallbackAt = g_pCallback(g_pCallbackAt);
                        }
                    }
                    dst++;
                }
            } else {
                TJZIP_ParseRawDataBlock__FPPUcT0PUi(&src, &dst, crc);
            }
        }
        if (backwards != (src < dst)) {
            return 0;
        }
    }
    *crc = ~*crc;
    return abs(dst - dstStart);
}
