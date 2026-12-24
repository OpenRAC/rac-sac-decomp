/* OperaLaserQwark_InitType__FP8MobyType -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the three line particle systems of the laser Qwark and looks up its sound.
 */

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef void (*LineUpdateFn)(void *data, int count, const struct PAR_Group *group,
                             const struct PAR_UpdateAndTesselateContext *context);

#define LINE_TEXTURE_0 254
#define LINE_TEXTURE_1 7
#define LINE_TEXTURE_2 255

extern int g_ParticleTextureHandles[];
extern int D_L18_00214258[3];
extern SOUND_ASSET_HANDLE D_L18_0034AFB0;
extern void Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *data, int count, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, LineUpdateFn update);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ int RegisterLine(int layer, int texture)
{
    return Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        layer, texture, 0, 0, 0, 3, Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
}

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void OperaLaserQwark_InitType__FP8MobyType(struct MobyType *type)
{
    D_L18_00214258[0] = RegisterLine(28, g_ParticleTextureHandles[LINE_TEXTURE_0]);
    D_L18_00214258[1] = RegisterLine(27, g_ParticleTextureHandles[LINE_TEXTURE_1]);
    D_L18_00214258[2] = RegisterLine(28, g_ParticleTextureHandles[LINE_TEXTURE_2]);
    LoadSound(&D_L18_0034AFB0, 0x6DBE0EA3, 0x2ED5382);
}
