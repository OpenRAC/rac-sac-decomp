/* SCRNGALACTICMAP_CantGoFromGalacticMap__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a level cannot be reached from the galactic map.
 */

int SCRNGALACTICMAP_CantGoFromGalacticMap__FUi(unsigned int level)
{
    int locked = 0;

    switch (level) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 10:
        locked = 1;
        break;
    }
    return locked;
}
