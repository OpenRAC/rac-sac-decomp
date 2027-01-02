/* GCP_RefreshCameraProperties__FP4Mobyb -- 448 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_173F40.c.
 *
 * Points the camera driver at a position derived from the moby, gives it the
 * moby's facing and up vectors, sets height, elevation and collision
 * parameters, and then either enables camera collision and strafing or feeds
 * the player's joystick inputs to the camera, depending on a pad flag.
 */

typedef struct Pad {
    char pad_00[0x9C];
    float joyX_9C;
    float joyY_A0;
    char pad_A4[0xAA8];
    unsigned char strafe_B4C;
} Pad;

typedef struct PadRef {
    Pad *pad_00;
} PadRef;

typedef struct Moby {
    char pad_00[0x10];
    char up_10[0x10];
    char facing_20[0x38];
    PadRef *padRef_58;
} Moby;

extern char D_L05_00238140[];

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(void *dst, Moby *m, void *v);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(void *p, int flag, float f, void *inst);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(void *p);
extern void CAMDRIVER_SetBasisUp__FPC4VEC3b(void *p, int flag);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float x, int a, float y, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float x, int a, float y, int blend);
extern void CAMDRIVER_SetCollisionParameters__Ffffffffffffffffffff(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7,
                                                                  float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7,
                                                                  float s8, float s9, float s10);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_SetStrafing__Fb(int a);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);

void GCP_RefreshCameraProperties__FP4Mobyb(Moby *self, int flag)
{
    char tmp[0x10];
    Pad *pad;
    int n;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, self, D_L05_00238140);
    n = 2;
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(tmp, flag, 0.0f, 0);
    CAMDRIVER_SetTargetFacing__FPC4VEC3(self->facing_20);
    CAMDRIVER_SetBasisUp__FPC4VEC3b(self->up_10, flag);
    if (flag)
        n = 3;
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(4.6f, 100, 1.0f, n);
    CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(0.0f, 100, 1.0f, n);
    CAMDRIVER_SetCollisionParameters__Ffffffffffffffffffff(0.3f, 0.7f, 0.4f, 0.2f, -0.7f, 0.7f, 0.2f, 1.03f,
                                                          4.0f, 3.0f, 12.0f * (1.0f / 25.0f), 0.7f, 0.0f, 0.0f, 1.0f, 0.2f,
                                                          1.2f, 0.1f, 1.0f);
    pad = self->padRef_58->pad_00;
    if (pad->strafe_B4C != 0) {
        CAMDRIVER_SetCollision__FbN20(1, 1, 0);
        CAMDRIVER_SetStrafing__Fb(1);
    } else {
        CAMDRIVER_SetTargetJoyInputs__Fff(pad->joyX_9C, pad->joyY_A0);
    }
}
