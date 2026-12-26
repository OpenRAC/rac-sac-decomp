/* LEVEL_GetHeroSkinToLoad__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the hero skin that the current level asks for, or the usual one.
 *
 * For one group of levels the number of the level is tested again, and both ways choose the same skin. The
 * compiler joined the two ways, so the test itself is gone; what the retail code still holds is a copy of the
 * upper half of the address for this second read, which nothing uses. Which of the groups has the test cannot
 * be seen: each of them gives the same code.
 */

extern int G_levelId;

int LEVEL_GetHeroSkinToLoad__Fv(void)
{
    int skin = 11;

    switch (G_levelId) {
    case 5:
        skin = 22;
        break;
    case 15:
        skin = 12;
        break;
    case 21:
        skin = 2;
        break;
    case 12:
    case 18:
    case 23:
        skin = 18;
        break;
    case 27:
        skin = 23;
        break;
    case 3:
    case 9:
    case 14:
    case 25:
        if (G_levelId == 3) {
            skin = 1;
        } else {
            skin = 1;
        }
        break;
    }
    return skin;
}
