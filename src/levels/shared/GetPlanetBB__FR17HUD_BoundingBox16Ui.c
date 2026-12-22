/* GetPlanetBB__FR17HUD_BoundingBox16Ui -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the bounding box of the marker of a planet of the galactic map.
 */

struct HUD_BoundingBox16;
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int element, struct HUD_BoundingBox16 *box, float time);

void GetPlanetBB__FR17HUD_BoundingBox16Ui(struct HUD_BoundingBox16 *box, unsigned int planet)
{
    unsigned int element;

    switch (planet) {
    case 1:
        element = 222;
        break;
    case 2:
        element = 223;
        break;
    case 3:
        element = 224;
        break;
    case 4:
        element = 225;
        break;
    case 5:
        element = 226;
        break;
    case 6:
        element = 227;
        break;
    case 8:
        element = 229;
        break;
    case 9:
        element = 230;
        break;
    case 10:
        element = 231;
        break;
    case 11:
        element = 233;
        break;
    case 7:
        element = 228;
        break;
    default:
        element = 232;
        break;
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(element, box, 0.0f);
}
