extern float D_FE_0F00E0;
extern float D_FE_0F00E4;

void CAMERA_ResetNearFarDepth__Fv(void)
{
    D_FE_0F00E0 = 1.0f;
    D_FE_0F00E4 = 10000.0f;
}
