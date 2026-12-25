/* YetiBoulder_TypeInit__FP8MobyType -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the mesh that the boulder is drawn with among the forms of another type and
 * registers the dust and debris particle systems.
 */

typedef struct MobyForm {
    char pad_00[4];
    int mesh;                       /* 0x04 */
    char pad_08[0x18];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct ParticleSystem {
    int handle;                     /* 0x00 */
} ParticleSystem;

extern ParticleSystem D_L08_001F081C;
extern ParticleSystem D_L08_001F0820;
extern int D_L08_001F0824;
extern int g_ParticleTextureHandles[];

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);

void YetiBoulder_TypeInit__FP8MobyType(MobyType *type)
{
    MobyType *meshType = MOBY_GetType__FUi(0x69657FF4);
    MobyForm *form = meshType->forms;
    MobyForm *end = form + meshType->numForms;

    while (1) {
        if (form == end)
            break;
        if (form->id == 0xDB1C9489) {
            D_L08_001F0824 = form->mesh;
            break;
        }
        form++;
    }
    D_L08_001F0820.handle = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[125], 0, 1, 1, 1, 0, 1, 6, 0));
    D_L08_001F081C.handle = DEBRIS_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[51], 0, 1, 0, 1, 0, 3, 0, 0));
}
