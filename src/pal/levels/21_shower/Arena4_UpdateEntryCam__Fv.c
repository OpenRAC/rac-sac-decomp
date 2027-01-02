/* Arena4_UpdateEntryCam__Fv -- 168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the time of the entry camera, then gives the camera and the
 * controls back. A shaking entry shakes the camera until the end.
 */

typedef struct PLAYER {
    char pad_00[0x28C];
    int unk_28C;                            /* 0x28C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern struct { int frames; } D_L21_0028D18C;
extern unsigned char D_L21_0028D18B;
extern unsigned int D_L21_003D2878;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id,
    void *fn, void *arg);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);
extern void CAMSHAKE_RandomImpulse__Fff(float strength, float time);

void Arena4_UpdateEntryCam__Fv(void)
{
    if (D_L21_0028D18C.frames != 0) {
        g_pActivePlayer->unk_28C = 50;
        if (--D_L21_0028D18C.frames == 0) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            CONTROLLER_SetActiveContext__FUi(2);
            if (D_L21_0028D18B) {
                SOUND_StopPositionalSound__FUib(D_L21_003D2878, 1);
            }
        } else if (D_L21_0028D18B) {
            CAMSHAKE_RandomImpulse__Fff(2.0f, 5.0f);
        }
    }
}
