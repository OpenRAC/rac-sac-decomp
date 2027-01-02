/* GAMELOCDBASE_TranslateSystemToGameLanguage__Fi -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Converts the language number of the console into the language number of the game.
 * Anything the game does not know is English. The European release knows two more languages
 * of the console, 6 and 7.
 */

int GAMELOCDBASE_TranslateSystemToGameLanguage__Fi(int language)
{
    switch (language) {
    case 1:
    default:
        return 0;
    case 2:
        return 2;
    case 3:
        return 1;
    case 4:
        return 4;
    case 5:
        return 3;
    case 6:
        return 6;
    case 7:
        return 5;
    }
}
