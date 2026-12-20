/* CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the camera azimuth from a cosine: the sine is derived from the cosine,
 * the two blend vectors of the global azimuth block give the angle through
 * atan2, and the result is forwarded to the shared azimuth setter.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_003748.c.
 */
typedef struct CamAzimuthBlend {
    float f00;               /* 0x00 */
    char pad04[4];           /* 0x04 */
    float f08;               /* 0x08 */
    char pad0C[0xC];         /* 0x0C */
    float f18;               /* 0x18 */
    char pad1C[4];           /* 0x1C */
    float f20;               /* 0x20 */
} CamAzimuthBlend;

extern CamAzimuthBlend D_L01_002D5BF4;
extern float cosf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void func_L01_00C558(int a, float c, float d, int b);

void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float x, int a, float y, int b)
{
    float c;
    float s;
    float u;
    float w;

    c = cosf(x);
    s = sqrtf(1.0f - c * c);
    if (x < 0.0f)
        s = -s;
    u = c * D_L01_002D5BF4.f00 + s * D_L01_002D5BF4.f08;
    w = c * D_L01_002D5BF4.f18 + s * D_L01_002D5BF4.f20;
    func_L01_00C558(a, atan2f(w, u), y, b);
}
