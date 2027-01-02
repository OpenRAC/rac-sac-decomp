/* LEVELSTARTUP_GetLegalMovieFileName__FUi -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Builds the path of the legal movie for a language; an unknown language uses
 * the first name of the table.
 */

typedef struct GlobalVars {
    unsigned char pad_00[0x18];
    int wideScreen;              /* 0x18 */
} GlobalVars;

extern GlobalVars *pGV;
extern const char *const D_FE_00105350[12];
extern const char D_FE_001209C0[];
extern const char D_FE_001209E8[];
extern const char D_FE_0011E990[];

extern const char *Make__9ApeStringPCce(const char *format, ...);

const char *LEVELSTARTUP_GetLegalMovieFileName__FUi(unsigned int language)
{
    if (language >= 12)
        language = 0;
    return Make__9ApeStringPCce(D_FE_001209C0, D_FE_00105350[language], pGV->wideScreen ? D_FE_001209E8 : D_FE_0011E990);
}
