/* DistortWave_Register__FUiPC17DistortWaveConfig -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the vertex format and primitive type of the material, then creates and
 * registers a distortion wave particle system sized by the segment count of the configuration.
 * Returns the index of the registered system.
 */

typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct PAR_System {
    int words[8];
} PAR_System;

typedef struct DistortWaveConfig {
    char pad_00[0x18];
    int segments;               /* 0x18 */
} DistortWaveConfig;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*update)(void *data, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context),
    int size, int first, int vertices, void (*init)(PAR_Group *group));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern int func_L04_1581E8(void *data, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

int DistortWave_Register__FUiPC17DistortWaveConfig(unsigned int material, const DistortWaveConfig *config)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 1);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, func_L04_1581E8, 0x30, 0, config->segments + 2, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}
