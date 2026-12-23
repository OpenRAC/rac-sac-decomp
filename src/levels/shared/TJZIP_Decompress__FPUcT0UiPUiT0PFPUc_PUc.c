/* TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decompresses a TJZIP stream: parses raw data blocks and dictionary codes,
 * copies bytes to the destination while updating a CRC, installs the read
 * callback, and returns the decompressed length, or 0 if the source and
 * destination cursors cross.
 */

typedef unsigned char u8;

extern u8 *(*g_pCallback)(u8 *lim);
extern u8 *g_pCallbackAt;
extern unsigned g_signatureTable[];

extern unsigned TJZIP_ParseDictionaryCode__FPPUcT0PUi(u8 **src, u8 **dst, unsigned *crc);
extern void TJZIP_ParseRawDataBlock__FPPUcT0PUi(u8 **src, u8 **dst, unsigned *crc);
extern int abs(int);

static __inline__ void UpdateCrc(unsigned *crc, u8 value)
{
    *crc = (*crc >> 8) ^ g_signatureTable[value ^ (*crc & 0xFF)];
}

/* Steps the source cursor and lets the reader refill its buffer near the limit. */
static __inline__ void Advance(u8 **src)
{
    u8 *q = ++*src;

    if (g_pCallback != 0) {
        if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20)
            g_pCallbackAt = g_pCallback(g_pCallbackAt);
    }
}

unsigned TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(u8 *src, u8 *dst, unsigned srcLen,
    unsigned *crc, u8 *callbackAt, u8 *(*callback)(u8 *))
{
    u8 *srcStart;
    u8 *dstStart;
    int backwards;
    unsigned n;
    unsigned i;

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
                    UpdateCrc(crc, *src);
                    Advance(&src);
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
