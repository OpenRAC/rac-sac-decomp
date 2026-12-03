extern float D_FE_13F63C;
extern float DISPLAY_CalcFovX__Ff(float vertical_fov);
extern void CAMERA_SetFovX__Ff(float horizontal_fov);

void CAMERA_SetFov__Ff(float vertical_fov)
{
    D_FE_13F63C = vertical_fov;
    CAMERA_SetFovX__Ff(DISPLAY_CalcFovX__Ff(vertical_fov));
}
