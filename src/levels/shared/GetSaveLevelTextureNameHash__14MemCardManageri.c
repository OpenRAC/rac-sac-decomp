/* GetSaveLevelTextureNameHash__14MemCardManageri -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the hash of the name of the picture that stands for a level in the save
 * menu. Levels 1 to 3 have a branch of their own although it returns the same hash
 * as the default.
 */

unsigned int GetSaveLevelTextureNameHash__14MemCardManageri(int level)
{
    switch (level) {
    case 1:
    case 2:
    case 3:
        return 0xF84925BB;
    case 4:
    case 5:
    case 6:
        return 0x3275CA6E;
    case 7:
    case 8:
    case 9:
        return 0xD6D5E73B;
    case 10:
    case 11:
    case 12:
        return 0x3C88F48A;
    case 13:
    case 14:
    case 15:
        return 0xBE9BD39A;
    case 16:
    case 17:
    case 18:
        return 0x6F7C1A7B;
    case 19:
    case 20:
    case 21:
        return 0x32F2CAA6;
    case 22:
    case 23:
    case 24:
        return 0x53A4B81D;
    case 25:
    case 26:
    case 27:
        return 0x8B511C47;
    case 28:
    case 29:
    case 30:
        return 0xA45A5B5B;
    case 31:
        return 0x90068358;
    default:
        return 0xF84925BB;
    }
}
