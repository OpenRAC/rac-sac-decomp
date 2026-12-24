/* GAMEMAP_SetMapPixelTexture__FUsUsUi17eGAMEMAP_MAP_TYPE -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes one pixel of a map image. Type 3 is a one-bit image with 64 bytes
 * per row, the other types have four bits per pixel and 256 bytes per row.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A79D0.c.
 */

typedef struct tGAMEMAP_Memory {
    char pad_00[0x4032C];
    unsigned char *field_4032C; /* 0x4032C */
    unsigned char *field_40330; /* 0x40330 */
} tGAMEMAP_Memory;

extern tGAMEMAP_Memory GAMEMAP_g_Memory;
extern unsigned char D_FE_00164FA0[];
extern unsigned char D_FE_001B2AC0[];

extern int GAMEMAP_IsMapValid__Fv(void);

static __inline__ unsigned char *GetTexture(int type)
{
    switch (type) {
    case 3:
        return D_FE_001B2AC0;
    case 0:
        return GAMEMAP_g_Memory.field_40330;
    case 1:
        return GAMEMAP_g_Memory.field_4032C;
    case 2:
        return D_FE_00164FA0;
    default:
        return 0;
    }
}

void GAMEMAP_SetMapPixelTexture__FUsUsUi17eGAMEMAP_MAP_TYPE(unsigned short x, unsigned short y, unsigned int value,
                                                            int type)
{
    if (GAMEMAP_IsMapValid__Fv() == 0 || x > 0x200 || y > 0x200) {
        return;
    }
    if (type == 3) {
        unsigned char *texture;
        unsigned char *pixel;
        unsigned int bit;
        unsigned short column;
        unsigned short index;

        texture = GetTexture(type);
        bit = ~x & 7;
        column = x >> 3;
        index = y << 6;
        index += column;
        pixel = texture + index;
        *pixel = (*pixel & ~(1 << bit)) | (value << bit);
    } else {
        unsigned char *pixel;
        unsigned int shift;
        unsigned char mask;
        unsigned short column;
        unsigned int index;

        pixel = GetTexture(type);
        if (pixel != 0) {
            shift = (x & 1) ? 0 : 4;
            column = x >> 1;
            index = y << 8;
            index += column;
            pixel += index;
            mask = 0xF << shift;
            value <<= shift;
            *pixel = (*pixel & ~mask) | value;
        }
    }
}
