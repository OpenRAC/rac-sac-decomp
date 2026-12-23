/* SCRNGALACTICMAP_Init__Fv -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the galactic map: refreshes the missions, fills the table of points on
 * the unit circle and registers the two text targets.
 */

typedef struct {
    float x;
    float y;
} VEC2;

extern int D_L01_0025EF00;
extern VEC2 D_L01_003A65B0[60];
extern unsigned char *D_L01_0026238C;
extern unsigned char *D_L01_00262390;
extern int D_L01_00262388;

extern void MISSION_UpdateMissionStates__Fv(void);
extern float cosf(float x);
extern float sinf(float x);
extern int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int slot, unsigned int bank, unsigned char *buffer);
extern void func_L01_09B6A0(void);

void SCRNGALACTICMAP_Init__Fv(void)
{
    unsigned int i;

    D_L01_0025EF00 = 0;
    MISSION_UpdateMissionStates__Fv();
    for (i = 0; i < 60; i++) {
        D_L01_003A65B0[i].x = cosf(i * (6.2831855f / 60.0f));
        D_L01_003A65B0[i].y = -sinf(i * (6.2831855f / 60.0f));
    }
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 11, D_L01_0026238C);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(1, 10, D_L01_00262390);
    D_L01_00262388 = 0;
    func_L01_09B6A0();
}
