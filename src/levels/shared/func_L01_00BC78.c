/* func_L01_00BC78 -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the camera for one frame. While the check of a try fails it tries
 * other azimuths, to one side and the other in turn and further away each time,
 * until one passes or the tries run out; then it finishes the frame. Last it
 * sets the object's alpha: full, or reduced when the distance is negative. The
 * retail computes a fade there, but the positive part it takes is always zero
 * for a negative distance, so the reduced alpha is always 32.
 */

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short freeze;          /* 0x42 */
} GlobalVars;

typedef struct CameraFlags {
    unsigned char unk_0[2];
    unsigned char unk_2_0 : 5;
    unsigned char alwaysUpdate : 1; /* bit 21 */
    unsigned char unk_2_6 : 2;
    unsigned char unk_3[5];
} __attribute__((aligned(8))) CameraFlags;

typedef struct FollowedObject {
    char pad_00[0xA0];
    unsigned long long unk_A0_0 : 41; /* 0xA0 */
    unsigned long long alpha : 8;   /* bit 41 */
    unsigned long long unk_A0_49 : 15;
} FollowedObject;

typedef struct CameraDriver {
    char pad_000[0x40];
    CameraFlags flags;              /* 0x040 */
    char pad_048[0x58];
    float azimuth;                  /* 0x0A0 */
    char pad_0A4[4];
    float goalAzimuth;              /* 0x0A8 */
    char pad_0AC[0x1C];
    float defaultElevation;         /* 0x0C8 */
    float distance;                 /* 0x0CC */
    char pad_0D0[0x180];
    FollowedObject *object;         /* 0x250 */
    char pad_254[0x74];
    int blockedState;               /* 0x2C8 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;
extern GlobalVars *pGV;
extern int D_L01_0024D1E8;
extern float D_L01_0024D1EC;
extern void func_L01_00C558(float angle, int index, float f, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float angle, int index, float f, int blend);
extern void func_L01_00CBA8(void);
extern void func_L01_00CE18(void);
extern void func_L01_00D570(void);
extern void func_L01_00DA60(void);
extern void func_L01_00DBA0(void);
extern void func_L01_00D028(void);
extern void func_L01_00F550(void);
extern void func_L01_00F310(void);
extern int func_L01_010840(float azimuth);
extern void func_L01_011178(void);
extern void func_L01_012830(void);
extern void func_L01_013878(void);
extern void func_L01_012B20(void);
extern void func_L01_013C10(void);
extern void func_L01_013C48(void);
extern void func_L01_00E8B0(void);
extern void func_L01_014350(void);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ unsigned char AlwaysUpdates(const CameraDriver *driver)
{
    return driver->flags.alwaysUpdate;
}

static __inline__ float Positive(float x)
{
    return (x + __builtin_fabsf(x)) * 0.5f;
}

CameraDriver *func_L01_00BC78(void)
{
    if (AlwaysUpdates(&D_L01_002D5BA0) || pGV->freeze == 0) {
        float goal = D_L01_002D5BA0.goalAzimuth;
        int tries = 0;

        while (1) {
            float old = D_L01_002D5BA0.azimuth;

            func_L01_00CBA8();
            func_L01_00CE18();
            func_L01_00D570();
            func_L01_00DA60();
            func_L01_00DBA0();
            func_L01_00D028();
            func_L01_00F550();
            func_L01_00F310();
            if (tries >= D_L01_0024D1E8) {
                D_L01_002D5BA0.blockedState = 5;
                break;
            }
            if (func_L01_010840(old))
                break;
            func_L01_00C558(WrapAngle(goal - 3.1415927f
                                      + (1.0f - 2.0f * (tries & 1)) * D_L01_0024D1EC * (tries >> 1)),
                            1000, 0.0f, 3);
            CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(D_L01_002D5BA0.defaultElevation, 1000, 0.0f, 3);
            tries++;
        }
        func_L01_011178();
        func_L01_012830();
        func_L01_013878();
        func_L01_012B20();
        func_L01_013C10();
        func_L01_013C48();
    } else {
        func_L01_00E8B0();
    }
    if (D_L01_002D5BA0.object != 0) {
        unsigned char alpha = 255;

        if (D_L01_002D5BA0.distance < 0.0f)
            alpha = (int)(Positive(D_L01_002D5BA0.distance - 1.25f) * 223.0f / -1.25f) + 32;
        D_L01_002D5BA0.object->alpha = alpha;
    }
    func_L01_014350();
    return &D_L01_002D5BA0;
}
