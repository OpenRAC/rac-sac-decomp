/* PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one emulated particle of type A: picks the draw layer from the requested depth
 * layer and the resolution, registers a particle system for the material, and clears the new
 * particle except for one field, which becomes 1. Returns null when no system or particle
 * is free. The pointer that memset returns is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode.c.
 */

typedef struct PART_TypeA {
    char pad_00[0x20];
    float unk_20;                   /* 0x20 */
    char pad_24[0x48];
} PART_TypeA;

typedef struct PAR_System {
    char pad_00[0x14];
} PAR_System;

extern int D_L01_000612A0();

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system, unsigned int material, int (*update)(), int particleSize, int field_0A, int priority, void (*groupCallback)());
extern int PAR_HackRegisterSystemPostInit__FPC10PAR_System(const PAR_System *system);
extern PART_TypeA *PAR_UnitEmit__Fi(int system);
extern PART_TypeA *PAR_Emit__FPiii(int *emitted, int system, int count);
extern void *memset(void *out, int value, unsigned int size);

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

PART_TypeA *PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(unsigned int layer, int blend, unsigned short texture, int access, int resolution)
{
    PAR_System system;
    PART_TypeA *particle;
    int id;
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        DrawLayer(layer, resolution), texture, blend == 0 && !IsFullResolution(resolution), 1, 1, 1, 0, blend, 10, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system,
        material,
        D_L01_000612A0, sizeof(PART_TypeA), 1, -1, 0);
    id = PAR_HackRegisterSystemPostInit__FPC10PAR_System(&system);
    if (id == -1) {
        return 0;
    }
    if (access == 1) {
        particle = PAR_UnitEmit__Fi(id);
        if (particle == 0) {
            return 0;
        }
    } else {
        int emitted;

        particle = PAR_Emit__FPiii(&emitted, id, 1);
        if (emitted == 0) {
            return 0;
        }
    }
    memset(particle, 0, sizeof(PART_TypeA));
    particle->unk_20 = 1.0f;
    return particle;
}
