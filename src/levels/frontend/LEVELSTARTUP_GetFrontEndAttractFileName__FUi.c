/* LEVELSTARTUP_GetFrontEndAttractFileName__FUi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the file name of the front end's attract movie, with the suffix that the global
 * setting selects.
 */

typedef struct GlobalVars {
    char pad_00[0x18];
    int field_18;                           /* 0x18 */
} GlobalVars;

extern GlobalVars *pGV;
extern const char D_FE_001209C0[];          /* "Movies/FrontEnd/%s%s.bik" */
extern const char D_FE_001209F0[];
extern const char D_FE_001209E8[];
extern const char D_FE_0011E990[];
extern const char *Make__9ApeStringPCce(const char *format, ...);

const char *LEVELSTARTUP_GetFrontEndAttractFileName__FUi(unsigned int index)
{
    return Make__9ApeStringPCce(D_FE_001209C0, D_FE_001209F0, pGV->field_18 ? D_FE_001209E8 : D_FE_0011E990);
}
