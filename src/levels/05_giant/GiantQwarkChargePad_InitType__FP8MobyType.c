/* GiantQwarkChargePad_InitType__FP8MobyType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates and builds the cylinder mesh of the charge pad and looks up its
 * two sounds.
 */

typedef struct MobyType MobyType;

typedef struct DRAW_VertexUVPos {
    unsigned short u, v;
    short x, y, z;
} DRAW_VertexUVPos;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(
    DRAW_VertexUVPos *vertices, int count, int sides, float bottom, float top, int closed);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

extern DRAW_VertexUVPos *D_L05_00203414;    /* cylinder vertices */
extern SOUND_ASSET_HANDLE D_L05_00336BD8[2];
extern const unsigned int D_L05_00238710[2];

void GiantQwarkChargePad_InitType__FP8MobyType(MobyType *type)
{
    D_L05_00203414 = VRAM_Alloc__FUi(14 * sizeof(DRAW_VertexUVPos));
    if (D_L05_00203414 == 0) {
        D_L05_00203414 = _Alloc__6ApeMemUi10ApeMemPooli(14 * sizeof(DRAW_VertexUVPos), 0, 16);
    }
    DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(D_L05_00203414, 14, 6, 1.0f, 0.5f, 1);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L05_00336BD8, 0x6DBE0EA3, D_L05_00238710, 2);
}
