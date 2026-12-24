/* FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the flying drops of goo and the decal
 * system of the marks they leave, and hands back both identifiers.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef void PAR_ClearFunc(PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

typedef struct PAR_System {
    int words[8];
} PAR_System;

typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DECAL_CircleVolume DECAL_CircleVolume;

extern DECAL_CSRampConfig D_L03_00297BB0;
extern DECAL_CircleVolume D_L03_00297BD0;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(DECAL_CSRampConfig *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(DECAL_CircleVolume *volume);
extern int DECAL_UVRampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, PAR_ClearFunc *clear);
extern int func_L03_171698(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

void FlingyGoo_RegisterParticleSystem__FRiUiT0UiPFP9PAR_Group_v(int *dropSystem, unsigned int dropMaterial, int *markSystem, unsigned int markMaterial, PAR_ClearFunc *clear)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(dropMaterial, 10), 0),
        func_L03_171698, 0x34, 0, -1, 0);
    *dropSystem = PAR_RegisterSystem__FPC10PAR_System(&system);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L03_00297BB0);
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(&D_L03_00297BD0);
    *markSystem = DECAL_UVRampSystemRegister__FUiPFP9PAR_Group_v(markMaterial, clear);
}
