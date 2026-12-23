/* Clank_GetBestBounceLand__FP17MU_ParabolaConfigP4VEC3P5CLANKf -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the nearest safe place that Clank can reach with a bounce of the given
 * duration; without one, gives the nearest safe place and returns false.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int pad_0C;
    void *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct MU_ParabolaConfig {
    float duration;             /* 0x00 */
    VEC3 start;                 /* 0x04 */
    VEC3 end;                   /* 0x10 */
    VEC3 velocity;              /* 0x1C */
    VEC3 gravity;               /* 0x28 */
} MU_ParabolaConfig;

typedef struct CLANK {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xFA8];
    VEC3 safePlace[3];          /* 0xFE4 */
    int pad_1008;
    unsigned char safeCount;    /* 0x100C */
} CLANK;

extern float fabsf(float x);
extern void MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(MU_ParabolaConfig *config, const VEC3 *start, const VEC3 *end, float time, float gravity);
extern int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(float *time, VEC3 *pos, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *velocity, const VEC3 *gravity, float step, float maxTime, int flags, int ignore);

static __inline__ float DistanceSqXZ(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return fabsf(a - b) <= tolerance;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Clank_GetBestBounceLand__FP17MU_ParabolaConfigP4VEC3P5CLANKf(MU_ParabolaConfig *config, VEC3 *land, CLANK *clank, float time)
{
    const VEC3 *nearest = clank->safePlace;
    float best = 1e30f;
    int found = 0;
    float nearestDist = 1e30f;
    unsigned int i;

    for (i = 0; i < clank->safeCount; i++) {
        float dist = DistanceSqXZ(&clank->safePlace[i], &clank->pos);
        float minDist = 1.0f;
        float tolerance = 0.1f;
        float minUp = 0.9f;

        if (dist < best && dist > minDist) {
            VEC3 hitPos;
            CollSurfaceInfo info;
            float hitTime;

            MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(config, &clank->pos, &clank->safePlace[i], time, -9.8f);
            hitTime = 0.0f;
            if (MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(&hitTime, &hitPos, &info, &config->start, &config->velocity, &config->gravity, 0.01f, 50.0f, 0x868, 0)) {
                if (fabsf(info.normal.y) > minUp) {
                    unsigned char onTime = IsNear(time, hitTime, tolerance);

                    if (onTime) {
                        found = 1;
                        best = dist;
                        CopyVec(land, &clank->safePlace[i]);
                    }
                }
            }
        }
        if (dist < nearestDist && dist > minDist) {
            nearestDist = dist;
            nearest = &clank->safePlace[i];
        }
    }
    if (!found)
        CopyVec(land, nearest);
    return found;
}
