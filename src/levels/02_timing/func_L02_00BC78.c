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
extern void func_L02_00C520(float azimuth, int frames, float speed, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int frames, float speed, int blend);
extern int func_L02_00CB70(void);
extern int func_L02_00CDE0(void);
extern int func_L02_00D538(void);
extern int func_L02_00DA28(void);
extern int func_L02_00DB68(void);
extern int func_L02_00CFF0(void);
extern int func_L02_00F518(void);
extern void func_L02_00F2D8(void);
extern int func_L02_010808(float distance);
extern int func_L02_011140(void);
extern int func_L02_0127F8(void);
extern int func_L02_013840(void);
extern int func_L02_012AE8(void);
extern int func_L02_013BD8(void);
extern int func_L02_013C10(void);
extern CameraDriver *func_L02_014318(void);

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

        func_L02_00CB70();
        func_L02_00CDE0();
        func_L02_00D538();
        func_L02_00DA28();
        func_L02_00DB68();
        func_L02_00CFF0();
        func_L02_00F518();
        func_L02_00F2D8();
        if (tries >= D_L02_001F3A68) {
            D_L02_00272020.state = 5;
            break;
        }
        if (func_L02_010808(distance)) {
            break;
        }
        func_L02_00C520(WrapAngle(azimuth - 3.1415927f + (1.0f - 2.0f * (tries & 1)) * D_L02_001F3A6C * (tries >> 1)), 1000, 0.0f, 3);
        tries++;
        CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(D_L02_00272020.elevation, 1000, 0.0f, 3);
    }
    func_L02_011140();
    func_L02_0127F8();
    func_L02_013840();
    func_L02_012AE8();
    func_L02_013BD8();
    func_L02_013C10();
    if (D_L02_00272020.model != 0) {
        unsigned char alpha = 255;

        if (D_L02_00272020.height < 0.0f) {
            alpha = (int)(MaxZero(D_L02_00272020.height - 1.25f) * 223.0f / -1.25f) + 32;
        }
        SetBlendAlpha(D_L02_00272020.model, alpha);
    }
    func_L02_014318();
    return &D_L02_00272020;
}
