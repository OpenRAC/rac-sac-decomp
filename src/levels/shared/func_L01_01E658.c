/* func_L01_01E658 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the gadgets and the experience callback for a level, unlocks the
 * level that is running and applies the volume settings.
 */

extern int G_levelId;
extern unsigned char UPDATE_G_RequestAutoSaveNextLevelChange;

extern void GADGET_Init__Fv(void);
extern void GLOBALVARS_AddExperience__Fi(int amount);
extern void MOBY_RegisterGiveExperienceCB__FPFi_b(void (*callback)(int amount));
extern void func_L01_01E6B0(void);
extern void func_L01_01E770(void);
extern void GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv(void);

void func_L01_01E658(void)
{
    GADGET_Init__Fv();
    MOBY_RegisterGiveExperienceCB__FPFi_b(GLOBALVARS_AddExperience__Fi);
    func_L01_01E6B0();
    func_L01_01E770();
    GLOBALVARS_SetCanGoToLevel__FUib(G_levelId, 1);
    UPDATE_G_RequestAutoSaveNextLevelChange = 1;
    GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv();
}
