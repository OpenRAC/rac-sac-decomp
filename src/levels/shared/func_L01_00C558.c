/* func_L01_00C558 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests a new azimuth for the camera, wrapped to half a turn either way, and
 * locks the azimuth when the request is not a plain one.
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
    unsigned char unk_40;           /* 0x040 */
    unsigned char unk_41_0 : 6;     /* 0x041 */
    unsigned char faceRequested : 1;
    unsigned char unk_41_7 : 1;
    unsigned char unk_42_0 : 2;     /* 0x042 */
    unsigned char locked : 1;
    unsigned char unk_42_3 : 1;
    unsigned char unk_42_4 : 1;
    unsigned char unk_42_5 : 1;
    unsigned char unk_42_6 : 2;
    char pad_043[0x5D];
    CameraProperty azimuth;         /* 0x0A0 */
} CameraDriver __attribute__((aligned(16)));

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

#define TWO_PI 6.28318548f
#define BLEND_INPUT 2
#define BLEND_TIMED 3

extern CameraDriver D_L01_002D5BA0;
extern GlobalVars *pGV;

extern float floorf(float x);
extern void func_L01_00C528(CameraProperty *property, float goal, int priority, float time, int blend);

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / TWO_PI) + 0.5f) * TWO_PI;
}

static __inline__ unsigned char IsFaceRequested(const CameraDriver *driver)
{
    return driver->faceRequested;
}

static __inline__ unsigned char HasFlag21(const CameraDriver *driver)
{
    return driver->unk_42_5;
}

static __inline__ int IsBlend(int current, int blend)
{
    return current == blend;
}

static __inline__ void UpdateLock(CameraDriver *driver)
{
    driver->locked = driver->unk_42_3 = pGV->unk_42 != 0 && !HasFlag21(driver);
}

void func_L01_00C558(float angle, int priority, float time, int blend)
{
    angle = WrapAngle(angle);
    if (!IsBlend(blend, BLEND_INPUT))
        UpdateLock(&D_L01_002D5BA0);
    if (IsFaceRequested(&D_L01_002D5BA0)) {
        blend = BLEND_TIMED;
        D_L01_002D5BA0.unk_41_7 = 1;
    }
    func_L01_00C528(&D_L01_002D5BA0.azimuth, angle, priority, time, blend);
}
