/* func_L01_00CBA8 -- 620 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Brings the aim direction towards its goal for the aiming camera, handles the button that swings the
 * view back and starts the transition when one of the camera parts asks for it.
 *
 * One result that nothing reads, the test whether the up vector is zero, leaves no instruction of
 * its own; the retail code shows it in the saved register that keeps the high part of the vector's
 * address over both calls. Its exact text is not known.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* The driver of the player's camera. */
typedef struct CamDriver {
    char pad_000[0x20] __attribute__((aligned(8)));
    VEC3 goal;                      /* 0x020 */
    char pad_02C[0x14];
    unsigned char unk_40_0 : 6;
    unsigned char unk_6 : 1;        /* bit 6 */
    unsigned char unk_40_7 : 1;
    unsigned char unk_8 : 1;        /* bit 8 */
    unsigned char unk_40_9 : 1;
    unsigned char unk_10 : 1;       /* bit 10 */
    unsigned char unk_40_11 : 1;
    unsigned char unk_12 : 1;       /* bit 12 */
    unsigned char unk_13 : 1;       /* bit 13 */
    unsigned char unk_14 : 1;       /* bit 14 */
    unsigned char unk_15 : 1;       /* bit 15 */
    unsigned char unk_40_16 : 8;
    unsigned char unk_40_24 : 8;
    VEC3 goalUp;                    /* 0x044 */
    float speed;                    /* 0x050 */
    VEC3 forward;                   /* 0x054 */
    VEC3 up;                        /* 0x060 */
    VEC3 left;                      /* 0x06C */
    char pad_078[0x10];
    int mode_88;                    /* 0x088 */
    char pad_08C[0x10];
    int mode_9C;                    /* 0x09C */
    float yaw;                      /* 0x0A0 */
    char pad_0A4[4];
    float yawGoal;                  /* 0x0A8 */
    int field_AC;                   /* 0x0AC */
    int mode_B0;                    /* 0x0B0 */
    char pad_0B4[0x10];
    int mode_C4;                    /* 0x0C4 */
    char pad_0C8[0x110];
    VEC3 position;                  /* 0x1D8 */
    char pad_1E4[0x10];
    int mode_1F4;                   /* 0x1F4 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;
extern void MU_DampedSpringSlerp3DGuided__FP4VEC3PfPC4VEC3T2ff(VEC3 *axis, float *remaining, const VEC3 *from, const VEC3 *goal, float scale, float step);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *at, VEC3 *left, const VEC3 *up, const VEC3 *a, const VEC3 *b);
extern float func_L01_00B458(const VEC3 *a, const VEC3 *b);
extern void func_L01_00C558(int part, int mode, float yaw, float blend);
extern void func_L01_00B658(void);
extern unsigned int *CONTROLLER_GetState__FUi(unsigned int context);

/* The bits of the driver are read through functions that return one byte. */
static __inline__ unsigned char GetFlag8(const CamDriver *driver)
{
    return driver->unk_8;
}

static __inline__ unsigned char GetFlag10(const CamDriver *driver)
{
    return driver->unk_10;
}

static __inline__ unsigned char GetFlag12(const CamDriver *driver)
{
    return driver->unk_12;
}

static __inline__ unsigned char GetFlag14(const CamDriver *driver)
{
    return driver->unk_14;
}

static __inline__ unsigned char GetFlag15(const CamDriver *driver)
{
    return driver->unk_15;
}

static __inline__ float AngleDifference(float a, float b)
{
    float d = a - b;

    if (d > 3.14159274f) {
        d -= 6.28318548f;
    } else if (d < -3.14159274f) {
        d += 6.28318548f;
    }
    return d;
}

/* Tells whether the flat part of a vector is zero. */
static __inline__ int IsZeroFlat(const VEC3 *v)
{
    return v->x == 0.0f && v->y == 0.0f;
}

static __inline__ float GetYaw(const CamDriver *driver)
{
    return func_L01_00B458(&driver->position, &driver->forward);
}

/* Hands the direction over to the third part when bit 14 is set and bit 15 is not. */
static __inline__ void StartTurn(const CamDriver *driver)
{
    int start = GetFlag14(driver);
    int zero = IsZeroFlat(&D_L01_002D5BA0.up);

    if (start && !GetFlag15(driver)) {
        func_L01_00C558(driver->field_AC, 3, GetYaw(driver), 1.0f);
    }
}

void func_L01_00CBA8(void)
{
    MU_DampedSpringSlerp3DGuided__FP4VEC3PfPC4VEC3T2ff(&D_L01_002D5BA0.up, &D_L01_002D5BA0.speed, &D_L01_002D5BA0.goalUp, &D_L01_002D5BA0.goal, 10.0f * (1.0f / 25.0f), 0.716531336f);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&D_L01_002D5BA0.forward, &D_L01_002D5BA0.left, &D_L01_002D5BA0.up, &D_L01_002D5BA0.left, &D_L01_002D5BA0.forward);
    StartTurn(&D_L01_002D5BA0);
    D_L01_002D5BA0.unk_13 = 0;
    D_L01_002D5BA0.unk_14 = 0;
    D_L01_002D5BA0.unk_6 = 0;
    if (!GetFlag12(&D_L01_002D5BA0) && GetFlag10(&D_L01_002D5BA0)) {
        unsigned int *state = CONTROLLER_GetState__FUi(0x4A);

        if (state != 0 && (*state & 0x8000)) {
            float yaw = GetYaw(&D_L01_002D5BA0);

            if (__builtin_fabsf(AngleDifference(yaw, D_L01_002D5BA0.yaw)) < 2.09439516f) {
                D_L01_002D5BA0.unk_6 = 1;
            } else {
                D_L01_002D5BA0.yawGoal = yaw;
                D_L01_002D5BA0.unk_8 = 1;
            }
        }
    }
    if (GetFlag8(&D_L01_002D5BA0) || D_L01_002D5BA0.mode_88 == 3 || D_L01_002D5BA0.mode_9C == 3 || D_L01_002D5BA0.mode_B0 == 3
        || D_L01_002D5BA0.mode_C4 == 3 || D_L01_002D5BA0.mode_1F4 == 3) {
        func_L01_00B658();
    }
}
