/* IsUse3DDrawObjBaseOnMat__14DrawObjManagerUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a material is drawn with the three-dimensional draw objects,
 * from the vertex format in its bits 14 to 17.
 */

int IsUse3DDrawObjBaseOnMat__14DrawObjManagerUi(unsigned int material)
{
    switch ((material >> 14) & 0xF) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    default:
        return 1;
    case 8:
    case 9:
        return 0;
    case 10:
        break;
    }
    return 0;
}
