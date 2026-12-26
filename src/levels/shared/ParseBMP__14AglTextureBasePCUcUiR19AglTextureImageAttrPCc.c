/* ParseBMP__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc -- 1448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a Windows BMP image into memory from the temporary allocator. Pictures with a
 * palette of 16 or 256 colours keep their indices, with the rows put in order from top to
 * bottom; pictures of 24 or 32 bits become 32-bit colours. Pure magenta becomes fully transparent.
 * Returns whether the image was read. Warns with the given name about a header of another size,
 * more than one colour plane or a lack of memory; anything else that it cannot read is refused
 * without a warning.
 */

typedef struct AglTextureImageAttr {
    unsigned char *pixels;                  /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
    unsigned short depth;                   /* 0x08 */
    unsigned char *palette;                 /* 0x0C */
    unsigned short paletteSize;             /* 0x10 */
    unsigned short flags;                   /* 0x12, 1: the palette holds alpha */
} AglTextureImageAttr;

extern const char D_FE_00128428[];
extern const char D_FE_00128460[];
extern const char D_FE_001284A8[];
extern void *memset(void *to, int value, unsigned int size);
extern void *memcpy(void *to, const void *from, unsigned int size);
extern void *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(void *self, unsigned int size);
extern void Warn__6ApeLogPCce(const char *format, ...);

static __inline__ short Read16(const unsigned char *data, int at)
{
    return data[at] | (data[at + 1] << 8);
}

static __inline__ unsigned int Read32(const unsigned char *data, int at)
{
    return data[at] | (data[at + 1] << 8) | (data[at + 2] << 16) | (data[at + 3] << 24);
}

int ParseBMP__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(const unsigned char *data, unsigned int size, AglTextureImageAttr *attr, const char *name)
{
    if (data[0] == 'B' && data[1] == 'M') {
        unsigned int offset = Read32(data, 0x0A);

        if (Read16(data, 0x0E) == 40) {
            attr->width = Read16(data, 0x12);
            attr->height = Read16(data, 0x16);
            if (Read16(data, 0x1A) == 1) {
                unsigned int depth = Read16(data, 0x1C);
                unsigned int colors = Read32(data, 0x2E);

                if ((attr->width * depth) >> 3 == 0) {
                    return 0;
                }
                attr->depth = depth;
                switch (depth) {
                case 4:
                case 8: {
                    unsigned int bytes;
                    unsigned char *to;
                    unsigned int count = colors;
                    unsigned int i;

                    if (count == 0) {
                        count = 1 << depth;
                    }
                    attr->paletteSize = 1 << depth;
                    bytes = attr->paletteSize * 4;
                    attr->palette = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), bytes);
                    if (attr->palette != 0) {
                        memset(attr->palette, 0, bytes);
                        data += 0x36;
                        to = attr->palette;
                        for (i = 0; i < count; i++) {
                            /* The retail code keeps this 255 apart from the 255 of the comparisons.
                               The wide type is our choice: a narrower one shares one register, and the
                               retail code stores only the low byte, so its width is not known. */
                            long long alpha = 0xFF;

                            if (data[0] == 0xFF && data[1] == 0 && data[2] == 0xFF) {
                                to[2] = 0;
                                to[1] = 0;
                                to[0] = 0;
                                to[3] = 0;
                            } else {
                                to[2] = data[0];
                                to[1] = data[1];
                                to[0] = data[2];
                                if (attr->flags & 1) {
                                    to[3] = data[3];
                                } else {
                                    to[3] = alpha;
                                }
                            }
                            to += 4;
                            data += 4;
                        }
                        bytes = ((attr->width * depth) >> 3) * attr->height;
                        attr->pixels = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), bytes);
                        if (attr->pixels != 0) {
                            unsigned char *pixels = attr->pixels;
                            unsigned int height = attr->height;
                            unsigned int rowBytes = attr->width * attr->depth / 8;
                            unsigned int stride = (rowBytes + 3) / 4 * 4;

                            if (depth == 4) {
                                unsigned int y;

                                for (y = 0; y < height; y++) {
                                    unsigned char *row = pixels + (height - y - 1) * rowBytes;
                                    unsigned int x;

                                    for (x = 0; x < rowBytes; x++) {
                                        unsigned char pair = data[x];

                                        row[x] = ((pair & 0xF) << 4) | (pair >> 4);
                                    }
                                    data += stride;
                                }
                            } else {
                                unsigned int y;

                                for (y = 0; y < height; y++) {
                                    memcpy(pixels + (height - y - 1) * rowBytes, data + y * stride, rowBytes);
                                }
                            }
                            return 1;
                        }
                    }
                    break;
                }
                case 24:
                case 32: {
                    unsigned int bytes = attr->height * attr->width * 4;

                    attr->pixels = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), bytes);
                    if (attr->pixels != 0) {
                        unsigned int position;
                        unsigned short y;

                        if (depth == 24) {
                            attr->depth = 32;
                        }
                        position = offset;
                        for (y = 0; y < attr->height; y++) {
                            int bottom = y + 1;
                            const unsigned char *from = data + position;
                            unsigned char *to = attr->pixels + (attr->height - bottom) * attr->width * 4;
                            unsigned short x;

                            if (depth == 24) {
                                for (x = 0; x < attr->width; x++) {
                                    /* The retail code keeps this 255 apart from the 255 of the comparisons.
                                       The wide type is our choice: a narrower one shares one register, and the
                                       retail code stores only the low byte, so its width is not known. */
                                    long long alpha = 0xFF;

                                    if (from[0] == 0xFF && from[1] == 0 && from[2] == 0xFF) {
                                        to[0] = 0;
                                        to[1] = 0;
                                        to[2] = 0;
                                        to[3] = 0;
                                    } else {
                                        to[0] = from[2];
                                        to[1] = from[1];
                                        to[2] = from[0];
                                        to[3] = alpha;
                                    }
                                    to += 4;
                                    from += 3;
                                }
                                position += attr->width * 3;
                            } else {
                                for (x = 0; x < attr->width; x++) {
                                    if (from[0] == 0xFF && from[1] == 0 && from[2] == 0xFF) {
                                        to[0] = 0;
                                        to[1] = 0;
                                        to[2] = 0;
                                        to[3] = 0;
                                    } else {
                                        to[0] = from[2];
                                        to[1] = from[1];
                                        to[2] = from[0];
                                        to[3] = from[3];
                                    }
                                    to += 4;
                                    from += 4;
                                }
                                position += attr->width * 4;
                            }
                        }
                        return 1;
                    }
                    break;
                }
                default:
                    return 0;
                }
                Warn__6ApeLogPCce(D_FE_00128428, name);
            } else {
                Warn__6ApeLogPCce(D_FE_00128460, name);
            }
        } else {
            Warn__6ApeLogPCce(D_FE_001284A8, name, offset, Read32(data, 0x12));
        }
    }
    return 0;
}
