/* DrippyFire_RegisterParticleSystem__FUiUi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the two particle systems of the dripping fire, one for each
 * material, and returns both identifiers.
 * The pair of identifiers is copied once more before it is returned, as in the
 * original code.
 */

typedef struct PAR_System {
    int words[8];
} PAR_System;

typedef struct DrippyFireSystems {
    unsigned int first;                     /* 0x00 */
    unsigned int second;                    /* 0x04 */
} DrippyFireSystems;

extern char D_L01_0013DE70[];

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system, unsigned int material, const void *update, int size, int first, int second, int third);
extern unsigned int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

static __inline__ unsigned int PrepareMaterial(unsigned int material)
{
    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    return DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
}

DrippyFireSystems DrippyFire_RegisterParticleSystem__FUiUi(unsigned int first, unsigned int second)
{
    DrippyFireSystems systems;
    PAR_System system;
    unsigned int material;

    material = PrepareMaterial(first);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system, material, D_L01_0013DE70, 0x50, 0, -1, 0);
    systems.first = PAR_RegisterSystem__FPC10PAR_System(&system);
    material = PrepareMaterial(second);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system, material, D_L01_0013DE70, 0x50, 0, -1, 0);
    systems.second = PAR_RegisterSystem__FPC10PAR_System(&system);
    {
        DrippyFireSystems result = systems;

        return result;
    }
}
