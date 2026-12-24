/* LWSHRAPNEL_ComputeTrajectory__FP21LWSHRAPNEL_TrajectoryPC17LWSHRAPNEL_TroupePC4VEC3PC8MATRIX43ff -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random direction inside the emission cone around an axis, turns it
 * into world space, and picks a random speed between the limits of the troupe.
 * Returns the last random number drawn. The first of the two float parameters is
 * not used.
 */

typedef struct VEC3 {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];            /* 0x00 */
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 rotation;       /* 0x00 */
    VEC3 position;          /* 0x24 */
} MATRIX43;

typedef struct LWSHRAPNEL_Trajectory {
    VEC3 direction;         /* 0x00 */
    float speed;            /* 0x0C */
} LWSHRAPNEL_Trajectory;

typedef struct LWSHRAPNEL_Config {
    char pad_00[0x08];
    float speed_min;        /* 0x08 */
    float speed_max;        /* 0x0C */
    float cone_cosine;      /* 0x10 */
} LWSHRAPNEL_Config;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[0x1C];
    const LWSHRAPNEL_Config *config; /* 0x1C */
} LWSHRAPNEL_Troupe;

extern int rand(void);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);

/* Maps a rand() value kept as a float to a point between two bounds. */
static __inline__ float RandomBetween(float low, float high, float seed)
{
    return low + (high - low) * (seed * (1.0f / 2147483648.0f));
}

float LWSHRAPNEL_ComputeTrajectory__FP21LWSHRAPNEL_TrajectoryPC17LWSHRAPNEL_TroupePC4VEC3PC8MATRIX43ff(
    LWSHRAPNEL_Trajectory *out, const LWSHRAPNEL_Troupe *troupe, const VEC3 *axis, const MATRIX43 *matrix,
    float unused_seed, float cone_seed)
{
    const LWSHRAPNEL_Config *config = troupe->config;
    VEC3 direction;
    float turn_seed = (float)rand();
    float speed_seed = (float)rand();

    MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&direction, axis,
        RandomBetween(config->cone_cosine, 1.0f, cone_seed),
        turn_seed * (2.0f * 3.14159274f / 2147483648.0f) - 3.14159274f);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&out->direction, &matrix->rotation, &direction);
    out->speed = RandomBetween(config->speed_min, config->speed_max, speed_seed);
    return speed_seed;
}
