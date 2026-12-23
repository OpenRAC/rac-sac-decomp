/* PART_EMU_SpawnTexRepeatTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle system of an emulated type C particle with a
 * repeating texture and emits one cleared particle from it; returns null when
 * none is available.
 */

typedef struct PAR_System {
    int words[8];               /* 0x00 */
} PAR_System;

typedef struct PART_EMU_TypeC {
    unsigned char pad_00[0x70]; /* 0x00 */
} PART_EMU_TypeC;

extern const unsigned char D_L01_00061CA0[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system, unsigned int arg, const void *data, int size, int first, int second, int third);
extern int PAR_HackRegisterSystemPostInit__FPC10PAR_System(const PAR_System *system);
extern void *PAR_UnitEmit__Fi(int system);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ int Clamp(int value, int low, int high)
{
    value = value < high ? value : high;
    return value >= low ? value : low;
}

static __inline__ int IsFullResolution(int resolution)
{
    return resolution != 1;
}

/* The draw layer of a particle layer; layer 4 is drawn on its own. */
static __inline__ int DrawLayer(int layer, int resolution)
{
    if (layer == 4) {
        return 9;
    }
    layer = Clamp(layer, 0, 3);
    return (IsFullResolution(resolution) ? 0x17 : 0x13) - layer;
}

void *PART_EMU_SpawnTexRepeatTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(unsigned int layer, int blend, unsigned short texture, int access, int resolution)
{
    PAR_System system;
    PART_EMU_TypeC *particle;
    unsigned int material;
    int zwrite = blend == 0;
    int index;
    int count;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        DrawLayer(layer, resolution), texture, zwrite, 1, 1, 0, 0, blend, 7, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L01_00061CA0, sizeof(*particle), 1, -1, 0);
    index = PAR_HackRegisterSystemPostInit__FPC10PAR_System(&system);
    if (index == -1) {
        return 0;
    }
    if (access == 1) {
        particle = PAR_UnitEmit__Fi(index);
        if (particle == 0) {
            return 0;
        }
    } else {
        particle = PAR_Emit__FPiii(&count, index, 1);
        if (count == 0) {
            return 0;
        }
    }
    memset(particle, 0, sizeof(*particle));
    return particle;
}
