/* func_L02_00BC78 -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the camera for one frame: while the result is not accepted, other
 * azimuths are tried on both sides of the player, ever further from the back.
 * The player's model then fades with the camera elevation.
 */

typedef struct {
    char pad_00[0xA0];
    unsigned long long word;    /* 0xA0, blend alpha in bits 41..48 */
} CameraModel;

typedef struct {
    char pad_000[0xA0];
    float distance;             /* 0x0A0 */
    char pad_0A4[4];
    float azimuth;              /* 0x0A8 */
    char pad_0AC[0x1C];
    float elevation;            /* 0x0C8 */
    float height;               /* 0x0CC */
    char pad_0D0[0x180];
    CameraModel *model;         /* 0x250 */
    char pad_254[0x74];
    int state;                  /* 0x2C8 */
} CameraDriver;

extern CameraDriver D_L02_00272020;
extern float D_L02_001F3A6C;
extern int D_L02_001F3A68;

extern float fabsf(float x);
extern void func_L01_00C558(float azimuth, int frames, float speed, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int frames, float speed, int blend);
extern int func_L01_00CBA8(void);
extern int func_L01_00CE18(void);
extern int func_L01_00D570(void);
extern int func_L01_00DA60(void);
extern int func_L02_00DB68(void);
extern int func_L01_00D028(void);
extern int func_L01_00F550(void);
extern void func_L01_00F310(void);
extern int func_L01_010840(float distance);
extern int func_L01_011178(void);
extern int func_L01_012830(void);
extern int func_L01_013878(void);
extern int func_L01_012B20(void);
extern int func_L01_013C10(void);
extern int func_L01_013C48(void);
extern CameraDriver *func_L01_014350(void);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static __inline__ float MaxZero(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

static __inline__ void SetBlendAlpha(CameraModel *model, unsigned char alpha)
{
    unsigned long long mask = ~(0xFFULL << 41);

    model->word = (model->word & mask) | ((unsigned long long)alpha << 41);
}

CameraDriver *func_L02_00BC78(void)
{
    int tries = 0;
    float azimuth = D_L02_00272020.azimuth;

    while (1) {
        float distance = D_L02_00272020.distance;

        func_L01_00CBA8();
        func_L01_00CE18();
        func_L01_00D570();
        func_L01_00DA60();
        func_L02_00DB68();
        func_L01_00D028();
        func_L01_00F550();
        func_L01_00F310();
        if (tries >= D_L02_001F3A68) {
            D_L02_00272020.state = 5;
            break;
        }
        if (func_L01_010840(distance)) {
            break;
        }
        func_L01_00C558(WrapAngle(azimuth - 3.1415927f + (1.0f - 2.0f * (tries & 1)) * D_L02_001F3A6C * (tries >> 1)), 1000, 0.0f, 3);
        tries++;
        CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(D_L02_00272020.elevation, 1000, 0.0f, 3);
    }
    func_L01_011178();
    func_L01_012830();
    func_L01_013878();
    func_L01_012B20();
    func_L01_013C10();
    func_L01_013C48();
    if (D_L02_00272020.model != 0) {
        unsigned char alpha = 255;

        if (D_L02_00272020.height < 0.0f) {
            alpha = (int)(MaxZero(D_L02_00272020.height - 1.25f) * 223.0f / -1.25f) + 32;
        }
        SetBlendAlpha(D_L02_00272020.model, alpha);
    }
    func_L01_014350();
    return &D_L02_00272020;
}
