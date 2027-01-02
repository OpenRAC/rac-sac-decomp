/* func_L01_00F550 -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tilts the camera with the player's input: the tilt rate follows the input and
 * fades at the limits, and the look-up angle and its goal move by it.
 */

typedef struct CameraProperty {
    float value;                    /* 0x00 */
    float speed;                    /* 0x04 */
    float goal;                     /* 0x08 */
    int priority;                   /* 0x0C */
    int blend;                      /* 0x10 */
} CameraProperty;

typedef struct CameraDriver {
    char pad_000[0xB4];
    CameraProperty lookUp;          /* 0x0B4 */
    char pad_0C8[0x1AC];
    float tiltRate;                 /* 0x274 */
    char pad_278[4];
    float tiltInput;                /* 0x27C */
    char pad_280[0xD8];
    float goalLookUp;               /* 0x358 */
} CameraDriver __attribute__((aligned(16)));

#define TILT_DECAY (480.0f * 3.1415927f / 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f))
#define TILT_LIMIT (135.0f * 3.1415927f / 180.0f * (1.0f / 25.0f))
#define LOOK_UP_MIN -0.52359879f
#define LOOK_UP_MAX 0.261799395f

extern CameraDriver D_L01_002D5BA0;

extern float fabsf(float x);
extern float func_L01_00B348(float value, float delta, float step, float min, float max);

static __inline__ int IsInBlend(const int *current, int blend)
{
    return *current == blend;
}

void func_L01_00F550(void)
{
    if (!IsInBlend(&D_L01_002D5BA0.lookUp.blend, 2)) {
        D_L01_002D5BA0.tiltRate = 0.0f;
        return;
    }
    D_L01_002D5BA0.tiltRate = func_L01_00B348(D_L01_002D5BA0.tiltRate, D_L01_002D5BA0.tiltInput,
                                              TILT_DECAY, -TILT_LIMIT, TILT_LIMIT);
    if (D_L01_002D5BA0.lookUp.value + D_L01_002D5BA0.tiltRate < LOOK_UP_MIN)
        D_L01_002D5BA0.tiltRate = (D_L01_002D5BA0.tiltRate + fabsf(D_L01_002D5BA0.tiltRate)) * 0.5f;
    else if (D_L01_002D5BA0.lookUp.value + D_L01_002D5BA0.tiltRate > LOOK_UP_MAX)
        D_L01_002D5BA0.tiltRate = (D_L01_002D5BA0.tiltRate - fabsf(D_L01_002D5BA0.tiltRate)) * 0.5f;
    D_L01_002D5BA0.lookUp.value += D_L01_002D5BA0.tiltRate;
    D_L01_002D5BA0.goalLookUp += D_L01_002D5BA0.tiltRate;
}
