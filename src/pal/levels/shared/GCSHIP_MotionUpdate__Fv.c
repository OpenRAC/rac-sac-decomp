/* GCSHIP_MotionUpdate__Fv -- 668 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the ship from the stick. The steering sets the acceleration and the maximum speed
 * of the ship's local position, two damped springs follow the steering for the banking of
 * the ship, and the engine sound gets louder and higher with their distance from the centre.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct GCSSOUND_Handle { int id[4]; } GCSSOUND_Handle;

typedef struct Spring {
    float value;                            /* 0x00 */
    float speed;                            /* 0x04 */
    float target;                           /* 0x08 */
} Spring;

typedef struct GCSHIP {
    char pad_000[0x34];
    GCSSOUND_Handle engineSound;            /* 0x034 */
    char pad_044[0x40];
    VEC3 localCenter;                       /* 0x084 */
    char pad_090[0x6C];
    VEC3 localVelocity;                     /* 0x0FC */
    Spring bankX;                           /* 0x108 */
    Spring bankY;                           /* 0x114 */
    unsigned int slowdown;                  /* 0x120 */
    char pad_124[8];
    float steerX;                           /* 0x12C */
    float steerY;                           /* 0x130 */
    float steerStrength;                    /* 0x134 */
    float steerScale;                       /* 0x138 */
} GCSHIP;

typedef struct GCS {
    char pad_00000[0x4405C];
    float unk_4405C;                        /* 0x4405C */
} GCS;

extern GCSHIP g_gcship;
extern GCS g_gcs;
extern const VEC3 D_L24_0025C890;
extern const VEC3 D_L24_0025C8A0;
extern const VEC3 D_L24_0025C8B0;
extern const VEC3 D_L24_0025C8C0;
extern const VEC3 D_L24_0025C8D0;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void GCSHIP_AccelDecelBounded__FP4VEC3T0PC4VEC3N62(VEC3 *position, VEC3 *velocity, const VEC3 *oldPosition,
                                                          const VEC3 *oldVelocity, const VEC3 *accel, const VEC3 *decel,
                                                          const VEC3 *maxSpeed, const VEC3 *minimum, const VEC3 *maximum);
extern void GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(GCSSOUND_Handle *sound, float scale);
extern void GCSSOUND_ScalePitch__FP15GCSSOUND_Handlef(GCSSOUND_Handle *sound, float scale);
extern void GCSHIP_SetLocalCenter__FPC4VEC3(const VEC3 *center);

static __inline__ void UpdateSpring(float *value, float *speed, const Spring *spring, float rate, float decay)
{
    float offset = *value - spring->target;
    float v = (*speed + offset * rate) * decay;
    float next = v + offset * decay;

    *value = next + spring->target;
    *speed = v - next * rate;
}

void GCSHIP_MotionUpdate__Fv(void)
{
    VEC3 maxSpeed;
    VEC3 accel;
    VEC3 center;
    VEC3 *velocity = &g_gcship.localVelocity;
    float strength;
    float x;
    float y;
    float scale;
    float length;
    float volume;
    float pitch;

    g_gcs.unk_4405C = 3.0f;
    strength = g_gcship.steerStrength * g_gcship.steerScale;
    x = g_gcship.steerX * strength;
    y = g_gcship.steerY * strength;
    scale = 1.0f / (g_gcship.slowdown + 1.0f) + 0.2f;
    maxSpeed.x = D_L24_0025C8D0.x * fabsf(x) * scale;
    maxSpeed.y = D_L24_0025C8D0.y * fabsf(y) * scale;
    maxSpeed.z = D_L24_0025C8D0.z;
    accel.x = D_L24_0025C8C0.x * x;
    accel.y = D_L24_0025C8C0.y * y;
    accel.z = 0.0f;
    GCSHIP_AccelDecelBounded__FP4VEC3T0PC4VEC3N62(&center, velocity, &g_gcship.localCenter,
                                                  velocity, &accel, &D_L24_0025C8B0, &maxSpeed,
                                                  &D_L24_0025C890, &D_L24_0025C8A0);
    g_gcship.bankX.target = x * 0.3f;
    g_gcship.bankY.target = y * 0.3f;
    UpdateSpring(&g_gcship.bankX.value, &g_gcship.bankX.speed, &g_gcship.bankX, 10.0f * (1.0f / 25.0f), 0.71653134f);
    UpdateSpring(&g_gcship.bankY.value, &g_gcship.bankY.speed, &g_gcship.bankY, 10.0f * (1.0f / 25.0f), 0.71653134f);
    length = sqrtf(g_gcship.bankX.value * g_gcship.bankX.value + g_gcship.bankY.value * g_gcship.bankY.value) * (1.0f / 0.3f);
    volume = length * 0.5f + 0.5f;
    pitch = length * 0.3f + 0.5f;
    GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(&g_gcship.engineSound, volume);
    GCSSOUND_ScalePitch__FP15GCSSOUND_Handlef(&g_gcship.engineSound, pitch);
    GCSHIP_SetLocalCenter__FPC4VEC3(&center);
}
