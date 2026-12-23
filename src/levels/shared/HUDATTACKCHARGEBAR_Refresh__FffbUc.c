/* HUDATTACKCHARGEBAR_Refresh__FffbUc -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the attack charge bar on screen for some frames with new values, and grows or
 * shrinks its highlight.
 */

extern int D_L01_0025CA90;
extern float D_L01_0025CA94;
extern float D_L01_0025CA98;
extern float D_L01_0025CAA0;
extern float D_L01_0025CAA4;
extern unsigned char D_L01_0025CAA8;
extern unsigned int HUDATTACKCHARGEBAR_IsShowing__Fv(void);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed,
                                                  float acceleration, float deceleration, float maxSpeed);

void HUDATTACKCHARGEBAR_Refresh__FffbUc(float value, float maximum, int charged, unsigned char frames)
{
    HUDATTACKCHARGEBAR_IsShowing__Fv();
    D_L01_0025CA90 = frames;
    D_L01_0025CA94 = value;
    D_L01_0025CA98 = maximum;
    D_L01_0025CAA8 = charged;
    if (charged) {
        GU_AccelDescelFrameCorrect__FPffT0fff(&D_L01_0025CAA0, 1.0f, &D_L01_0025CAA4, 0.01f, 0.2f, 1.0f);
    } else {
        GU_AccelDescelFrameCorrect__FPffT0fff(&D_L01_0025CAA0, 0.0f, &D_L01_0025CAA4, 0.01f, 0.2f, 1.0f);
    }
}
