/* GAMELOCDBASE_TranslateSystemToGameLanguage__Fi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the language number of the console into the language number of the game.
 * Anything the game does not know is English.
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
    }
}
