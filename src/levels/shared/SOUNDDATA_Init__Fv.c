/* SOUNDDATA_Init__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the sound data config path string and loads the sound config XML.
 */

extern const char D_FE_00117AC0[];
extern const char D_FE_00117AB0[];
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void SOUNDDATA_LoadConfigXML__FPCc(const char *path);

void SOUNDDATA_Init__Fv(void)
{
    SOUNDDATA_LoadConfigXML__FPCc(Make__9ApeStringPCce(D_FE_00117AC0, D_FE_00117AB0));
}
