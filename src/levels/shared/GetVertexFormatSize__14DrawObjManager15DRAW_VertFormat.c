/* GetVertexFormatSize__14DrawObjManager15DRAW_VertFormat -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size in bytes of one vertex of the given format, or zero for an
 * unknown format.
 */

int GetVertexFormatSize__14DrawObjManager15DRAW_VertFormat(int format)
{
    switch (format) {
    case 1:
    case 3:
    case 5:
    case 10:
        return 16;
    case 2:
    case 9:
        return 10;
    case 4:
    case 6:
        return 20;
    case 7:
        return 24;
    case 8:
        return 12;
    default:
        return 0;
    }
}
