/* CrateShared_Register__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers, once, the two crate smoke particle systems and the remaining
 * shared crate resources.
 */

struct CrateShared_Troupe;

typedef struct CrateShared {
    unsigned char registered;   /* 0x00 */
    int smokeOuterSystem;       /* 0x04 */
    int smokeCenterSystem;      /* 0x08 */
    struct CrateShared_Troupe *troupes; /* 0x0C */
    unsigned char field_10;     /* 0x10 */
    unsigned char field_11;     /* 0x11 */
} CrateShared;

extern CrateShared g_crateShared;
extern int g_ParticleTextureHandles[];
extern unsigned int D_L01_003B0EDC;
extern unsigned int D_L01_003B0EE0;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_CrateSmokeOuterRegister__FUi(unsigned int material);
extern int GENPAR_CrateSmokeCenterRegister__FUi(unsigned int material);
extern void func_L01_1170E8(void);

void CrateShared_Register__Fv(void)
{
    if (!g_crateShared.registered) {
        g_crateShared.smokeOuterSystem = GENPAR_CrateSmokeOuterRegister__FUi(
            DRAW_SetMaterialTexHandle__FUii(D_L01_003B0EDC, g_ParticleTextureHandles[125]));
        g_crateShared.smokeCenterSystem = GENPAR_CrateSmokeCenterRegister__FUi(
            DRAW_SetMaterialTexHandle__FUii(D_L01_003B0EE0, g_ParticleTextureHandles[125]));
        func_L01_1170E8();
        g_crateShared.registered = 1;
    }
}
