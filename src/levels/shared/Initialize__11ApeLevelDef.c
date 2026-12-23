/* Initialize__11ApeLevelDef -- 668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the loader of every tag that a level definition file can contain.
 */

struct TiXmlElement;

typedef int (*ApeXMLFunc)(struct TiXmlElement *element);

extern char D_FE_001116A8[];
extern char D_FE_00111788[];
extern char D_FE_001117A0[];
extern char D_FE_001117B0[];
extern char D_FE_001117C8[];
extern char D_FE_001117E0[];
extern char D_FE_001117F8[];
extern char D_FE_00111818[];
extern char D_FE_00111838[];
extern char D_FE_00111858[];
extern char D_FE_00111878[];
extern char D_FE_00111898[];
extern char D_FE_001118B8[];
extern char D_FE_001118D0[];
extern char D_FE_001118E8[];
extern char D_FE_00111908[];
extern char D_FE_00111928[];
extern char D_FE_00111940[];
extern char D_FE_00111960[];
extern char D_FE_00111978[];
extern char D_FE_00111998[];
extern char D_FE_001119B0[];
extern char D_FE_001119D8[];
extern char D_FE_001119F8[];
extern char D_FE_00111A18[];
extern char D_FE_00111A40[];
extern char D_FE_00111A68[];

extern void RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(char *path, ApeXMLFunc func, int parseChildren);
extern int LevelDataCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int IncludeCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int LevelCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int LevelIncludeCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int CameraCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int FogCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int CombinedSanCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int SceneFileCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int DirectorFileCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int AnimFileCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int SoundFileCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int AtmosphericsCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int BloomCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int DofCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int DesaturationCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int RadialBlurCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int BlurCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int WarpScreenCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int ShadowCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int GeomTemplateCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int BGMusicCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int KnowledgeScriptFileCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int SettingFilesCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int PreCacheFilesCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int LevelSettingNameCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int LevelSndGroupNameCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);
extern int GuiFileCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element);

void Initialize__11ApeLevelDef(void)
{
    /* LevelData */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001116A8, LevelDataCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Include */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111788, IncludeCB__11ApeLevelDefP12TiXmlElement, 0);
    /* LevelData.Level */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001117A0, LevelCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Include */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001117B0, LevelIncludeCB__11ApeLevelDefP12TiXmlElement, 0);
    /* LevelData.Level.Camera */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001117C8, CameraCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Fog */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001117E0, FogCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.combinedSan */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001117F8, CombinedSanCB__11ApeLevelDefP12TiXmlElement, 0);
    /* LevelData.Level.SceneFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111818, SceneFileCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.DirectorFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111838, DirectorFileCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.AnimFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111858, AnimFileCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.SoundFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111878, SoundFileCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Atmospherics */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111898, AtmosphericsCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Bloom */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001118B8, BloomCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Dof */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001118D0, DofCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Desaturation */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001118E8, DesaturationCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.RadialBlur */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111908, RadialBlurCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Blur */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111928, BlurCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.WarpScreen */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111940, WarpScreenCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.Shadow */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111960, ShadowCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.GeomTemplate */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111978, GeomTemplateCB__11ApeLevelDefP12TiXmlElement, 0);
    /* LevelData.Level.BGMusic */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111998, BGMusicCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.KnowledgeScriptFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001119B0, KnowledgeScriptFileCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.SettingFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001119D8, SettingFilesCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.PreCacheFiles */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_001119F8, PreCacheFilesCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.LevelSettingName */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111A18, LevelSettingNameCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.LevelSndGroupName */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111A40, LevelSndGroupNameCB__11ApeLevelDefP12TiXmlElement, 1);
    /* LevelData.Level.GuiFile */
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00111A68, GuiFileCB__11ApeLevelDefP12TiXmlElement, 1);
}
