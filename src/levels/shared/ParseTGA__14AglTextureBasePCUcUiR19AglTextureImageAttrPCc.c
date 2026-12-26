/* ParseTGA__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a Truevision TGA image into memory from the temporary allocator: only pictures
 * without a palette that hold 24-bit colours, or 32-bit ones with 8 bits of alpha. The
 * pixels become 32-bit colours, and pure magenta becomes fully transparent. Returns whether
 * the image was read. Warns with the given name when it cannot be, except when the signature
 * at the end of the data is missing. The retail code also gives the offset of the pixels a
 * first value of 8. It reads this value only for the test of the 8 bits of alpha, never as
 * an offset.
 */

typedef struct AglTextureImageAttr {
    unsigned char *pixels;                  /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
    unsigned short depth;                   /* 0x08 */
} AglTextureImageAttr;

typedef struct TgaHeader {
    unsigned char idLength;                 /* 0x00 */
    unsigned char paletteType;              /* 0x01 */
    unsigned char imageType;                /* 0x02 */
    unsigned char palette[5];               /* 0x03 */
    unsigned char origin[4];                /* 0x08 */
    unsigned char widthLow;                 /* 0x0C */
    unsigned char widthHigh;                /* 0x0D */
    unsigned char heightLow;                /* 0x0E */
    unsigned char heightHigh;               /* 0x0F */
    unsigned char depth;                    /* 0x10 */
    unsigned char flags;                    /* 0x11 */
} TgaHeader;

extern const char D_FE_00128518[];
extern const char D_FE_00128598[];
extern const char D_FE_001285D8[];
extern const char D_FE_00128628[];
extern const char D_FE_00128660[];
extern int strncmp(const char *a, const char *b, unsigned int size);
extern void *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(void *self, unsigned int size);
extern void Warn__6ApeLogPCce(const char *format, ...);

int ParseTGA__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(const unsigned char *data, unsigned int size, AglTextureImageAttr *attr, const char *name)
{
    const TgaHeader *header = (const TgaHeader *)data;
    const char *footer = (const char *)data + (size - 18);
    unsigned char depth;
    unsigned int idLength;
    unsigned int offset;

    if (size < 18 || strncmp(footer, D_FE_00128518, 16) != 0) {
        return 0;
    }
    idLength = header->idLength;
    if (header->paletteType == 0 && header->imageType == 2) {
        offset = 8;
        attr->width = header->widthLow | (header->widthHigh << 8);
        attr->height = header->heightLow | (header->heightHigh << 8);
        depth = header->depth;
        attr->depth = depth;
        if (depth == 32 || depth == 24) {
            int flags = data[0x11];
            int alphaBits = flags & 0xF;

            if ((depth == 24 && alphaBits == 0) || (depth == 32 && alphaBits == 8)) {
                unsigned int bytes;
                int bottomUp;

                offset = idLength + sizeof(TgaHeader);
                bytes = attr->height * attr->width * 4;
                bottomUp = ((data[0x11] >> 5) ^ 1) & 1;

                attr->pixels = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), bytes);
                if (attr->pixels != 0) {
                    unsigned short y;

                    for (y = 0; y < attr->height; y++) {
                        const unsigned char *from = data + offset;
                        unsigned char *to;
                        unsigned short x;

                        if (bottomUp) {
                            to = attr->pixels + (attr->height - 1 - y) * attr->width * 4;
                        } else {
                            to = attr->pixels + y * attr->width * 4;
                        }
                        if (depth == 32) {
                            for (x = 0; x < attr->width; x++) {
                                if (from[0] == 0xFF && from[1] == 0 && from[2] == 0xFF) {
                                    to[0] = 0;
                                    to[1] = 0;
                                    to[2] = 0;
                                    to[3] = 0;
                                } else {
                                    to[0] = from[3];
                                    to[1] = from[2];
                                    to[2] = from[1];
                                    to[3] = from[0];
                                }
                                to += 4;
                                from += 4;
                            }
                            offset += attr->width * 4;
                        } else {
                            for (x = 0; x < attr->width; x++) {
                                /* The retail code keeps this 255 apart from the 255 of the comparisons.
                                   The wide type is our choice: a narrower one shares one register, and
                                   the retail code stores only the low byte, so its width is not known. */
                                long long alpha = 0xFF;

                                if (from[0] == 0xFF && from[1] == 0 && from[2] == 0xFF) {
                                    to[0] = 0;
                                    to[1] = 0;
                                    to[2] = 0;
                                    to[3] = 0;
                                } else {
                                    to[0] = alpha;
                                    to[1] = from[2];
                                    to[2] = from[1];
                                    to[3] = from[0];
                                }
                                to += 4;
                                from += 3;
                            }
                            offset += attr->width * 3;
                        }
                    }
                    return 1;
                }
                Warn__6ApeLogPCce(D_FE_00128598, name);
            } else {
                Warn__6ApeLogPCce(D_FE_001285D8, name);
            }
        } else {
            Warn__6ApeLogPCce(D_FE_00128628, name);
        }
    } else {
        Warn__6ApeLogPCce(D_FE_00128660, name);
    }
    return 0;
}
