/* ZillaBotWave_CreateWedgeEdge__FP4Mobyb -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a particle along one edge of the shock wave's wedge, drifting sideways and rising less the further back along
 * the edge it starts.
 *
 * The retail code itself tests a loop that runs only once, and computes the two top
 * points without reading them.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    VEC3 left; float lw;
    VEC3 up; float uw;
    VEC3 at; float aw;
    VEC3 pos; float pw;
} Moby;

typedef struct GENPAR_PointVolume { VEC3 pos; } GENPAR_PointVolume;
struct GENPAR_UVColorRotVelGravConfig;

extern int D_L05_002038E0;
extern const struct GENPAR_UVColorRotVelGravConfig D_L05_002038F0;
extern int rand(void);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(int system,
    const struct GENPAR_UVColorRotVelGravConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s) { out->x = a->x * s; out->y = a->y * s; out->z = a->z * s; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s) { out->x = a->x + b->x * s; out->y = a->y + b->y * s; out->z = a->z + b->z * s; }
static __inline__ float RandRange(float lo, float hi) { return (float)rand() * 4.656613e-10f * (hi - lo) + lo; }

void ZillaBotWave_CreateWedgeEdge__FP4Mobyb(Moby *moby, int leftSide)
{
    VEC3 tip;
    VEC3 edge;
    float drift[2];
    VEC3 topEnd;
    VEC3 topTip;
    float angle = leftSide ? 1.0f : -1.0f;
    float side;
    unsigned int i;

    Vec3AddScaled(&tip, &moby->pos, &moby->at, 2.0f);
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&edge, &moby->at, angle);
    Vec3Scale(&edge, &edge, -4.0f);

    side = leftSide ? 0.3f : -0.3f;
    drift[0] = side * moby->left.x;
    drift[1] = side * moby->left.z;

    topEnd.x = tip.x + edge.x;
    topEnd.z = tip.z + edge.z;
    topTip.x = tip.x;
    topTip.z = tip.z;
    topTip.y = tip.y + 1.5f;
    topEnd.y = tip.y + 1.5f;

    for (i = 0; i < 1; i++) {
        GENPAR_PointVolume volume;
        VEC3 velocity;
        float t = RandRange(0.0f, 1.0f);

        Vec3AddScaled(&volume.pos, &tip, &edge, t);
        velocity = (VEC3){ drift[0], RandRange(0.3f, 0.6f) * (1.0f - t), drift[1] };
        GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(D_L05_002038E0, &D_L05_002038F0, &volume, &velocity, 1, 0.0f, 0.0f);
    }
}
