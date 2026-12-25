/* IsReorderTag__FUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the text with this number starts with the character that marks a text whose
 * parts change places.
 */

extern unsigned char *GetStr__Fi(int id);

int IsReorderTag__FUi(unsigned int id)
{
    unsigned char *text = GetStr__Fi(id);

    if (text == 0)
        return 0;
    return *text == 0x91;
}
