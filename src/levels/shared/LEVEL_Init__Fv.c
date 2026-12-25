/* LEVEL_Init__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the completion flag, the bolt counts and the level variables, then runs
 * the start-up steps of the level and selects controller context 2.
 */

extern unsigned char D_L01_0031AAD0;
extern unsigned int G_nBoltsSpawned;
extern unsigned int G_nBoltsCollected;

extern void LevelVars_Clear__Fv(void);
extern void func_L01_01E618(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void func_L01_01EAC8(void);
extern void func_L01_01EB18(void);

void LEVEL_Init__Fv(void)
{
    D_L01_0031AAD0 = 0;
    G_nBoltsSpawned = 0;
    G_nBoltsCollected = 0;
    LevelVars_Clear__Fv();
    func_L01_01E618();
    CONTROLLER_SetActiveContext__FUi(2);
    func_L01_01EAC8();
    func_L01_01EB18();
}
