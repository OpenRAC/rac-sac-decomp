/* func_L01_042598 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one cell of a map that packs four 2-bit cells into each byte.
 */

typedef struct MapHeader {
    int unk_00;
    int width; /* 0x4 */
} MapHeader;

typedef struct CellMap {
    MapHeader *header;    /* 0x00 */
    char pad_04[0xC];
    unsigned char *cells; /* 0x10 */
} CellMap;

int func_L01_042598(CellMap *self, int row, int column)
{
    unsigned int index = row * self->header->width + column;
    int shift = (index & 3) * 2;

    return (self->cells[index >> 2] & (3 << shift)) >> shift;
}
