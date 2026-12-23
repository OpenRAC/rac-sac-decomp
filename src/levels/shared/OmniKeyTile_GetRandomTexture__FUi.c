/* OmniKeyTile_GetRandomTexture__FUi -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks one of the four tile textures at random, never the one given.
 */

extern int rand(void);

unsigned int OmniKeyTile_GetRandomTexture__FUi(unsigned int exclude)
{
    float value = (float)rand() * (1.0f / 2147483648.0f);

    if (exclude == 186) {
        if (value < 0.33f)
            return 183;
        if (value < 0.66f)
            return 185;
        return 184;
    } else if (exclude == 183) {
        if (value < 0.33f)
            return 186;
        if (value < 0.66f)
            return 185;
        return 184;
    } else if (exclude == 185) {
        if (value < 0.33f)
            return 186;
        if (value < 0.66f)
            return 183;
        return 184;
    } else if (exclude == 184) {
        if (value < 0.33f)
            return 186;
        if (value < 0.66f)
            return 183;
        return 185;
    } else {
        if (value < 0.25f)
            return 186;
        if (value < 0.5f)
            return 183;
        if (value < 0.75f)
            return 185;
        return 184;
    }
}
