/* func_L01_00F310 -- 572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the camera around its target with the player's input: the turn rate
 * follows the input, and the azimuth and its goals move by it.
 */

typedef struct CameraProperty {
    float value;                    /* 0x00 */
    float speed;                    /* 0x04 */
    float goal;                     /* 0x08 */
    int priority;                   /* 0x0C */
    int blend;                      /* 0x10 */
} CameraProperty;

typedef struct CameraDriver {
    char pad_000[0x40];
    unsigned char unk_40_0 : 4;     /* 0x040 */
    unsigned char adjusting : 1;
    unsigned char unk_40_5 : 1;
    unsigned char unk_40_6 : 2;
    unsigned char unk_41;           /* 0x041 */
    unsigned char unk_42_0 : 2;     /* 0x042 */
    unsigned char locked : 1;
    unsigned char unk_42_3 : 5;
    char pad_043[0x5D];
    CameraProperty azimuth;         /* 0x0A0 */
    char pad_0B4[0x98];
    float lockedAzimuth;            /* 0x14C */
    char pad_150[0x120];
    float turnRate;                 /* 0x270 */
    char pad_274[4];
    float turnInput;                /* 0x278 */
    char pad_27C[0xD8];
    float goalAzimuth;              /* 0x354 */
} CameraDriver __attribute__((aligned(16)));

#define PI 3.14159274f
#define TWO_PI 6.28318548f
#define TURN_DECAY (2880.0f * PI / 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f))
#define TURN_LIMIT (150.0f * PI / 180.0f * (1.0f / 25.0f))

extern CameraDriver D_L01_002D5BA0;

extern float fabsf(float x);
extern float func_L01_00B348(float value, float delta, float step, float min, float max);

static __inline__ float WrapAngle(float angle)
{
    if (angle > PI)
        angle -= TWO_PI;
    else if (angle < -PI)
        angle += TWO_PI;
    return angle;
}

static __inline__ int IsInBlend(const int *current, int blend)
{
    return *current == blend;
}

static __inline__ unsigned char IsLocked(const CameraDriver *driver)
{
    return driver->locked;
}

void func_L01_00F310(void)
{
    if (!IsInBlend(&D_L01_002D5BA0.azimuth.blend, 2)) {
        D_L01_002D5BA0.turnRate = 0.0f;
        return;
    }
    if (D_L01_002D5BA0.turnInput != 0.0f) {
        D_L01_002D5BA0.adjusting = 1;
        D_L01_002D5BA0.unk_40_5 = 1;
    }
    D_L01_002D5BA0.turnRate = func_L01_00B348(D_L01_002D5BA0.turnRate, D_L01_002D5BA0.turnInput,
                                              TURN_DECAY, -TURN_LIMIT, TURN_LIMIT);
    if (fabsf(D_L01_002D5BA0.turnRate) < 0.0009765625f)
        return;
    if (IsLocked(&D_L01_002D5BA0))
        D_L01_002D5BA0.lockedAzimuth = WrapAngle(D_L01_002D5BA0.lockedAzimuth + D_L01_002D5BA0.turnRate);
    D_L01_002D5BA0.azimuth.value = WrapAngle(D_L01_002D5BA0.azimuth.value + D_L01_002D5BA0.turnRate);
    D_L01_002D5BA0.goalAzimuth = WrapAngle(D_L01_002D5BA0.goalAzimuth + D_L01_002D5BA0.turnRate);
}
