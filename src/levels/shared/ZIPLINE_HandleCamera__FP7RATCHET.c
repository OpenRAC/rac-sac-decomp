/* ZIPLINE_HandleCamera__FP7RATCHET -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the camera driver into the zipline camera state: zeroes the joystick
 * targets, blends distance, height, azimuth and look-up from the camera
 * settings block, then disables control and the active camera and sets collision.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_050FF8.c.
 */
typedef struct ZipCamSettings {
    char pad_00[0x28];
    float f28;   /* 0x28 */
    float f2C;   /* 0x2C */
    float f30;   /* 0x30 */
    float f34;   /* 0x34 */
} ZipCamSettings;

typedef struct ZipGlobals {
    char pad_00[0x54];
    ZipCamSettings *cam_54;   /* 0x54 */
} ZipGlobals;

extern ZipGlobals *D_L03_003DDE90;

extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float v, float t, int id, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float v, float t, int id, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float v, float t, int id, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float v, float t, int id, int blend);
extern void CAMDRIVER_SetDriftAzimuthScale__Ff(float s);
extern void CAMDRIVER_EnableControl__Fb(int on);
extern void CAMDRIVER_SetActiveCam__Fb(int on);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);

void ZIPLINE_HandleCamera__FP7RATCHET(void *self)
{
    ZipCamSettings *cam;

    cam = D_L03_003DDE90->cam_54;
    CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(cam->f2C, 0.15f, 10, 0);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(cam->f30, 0.15f, 10, 0);
    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(cam->f28, 0.15f, 10, 0);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(cam->f34, 0.15f, 10, 0);
    CAMDRIVER_SetDriftAzimuthScale__Ff(0.0f);
    CAMDRIVER_EnableControl__Fb(0);
    CAMDRIVER_SetActiveCam__Fb(0);
    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
}
