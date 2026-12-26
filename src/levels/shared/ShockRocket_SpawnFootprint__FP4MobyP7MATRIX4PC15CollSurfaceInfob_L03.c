/* ShockRocket_SpawnFootprint__FP4MobyP7MATRIX4PC15CollSurfaceInfob -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves a scorch mark sized by the charge under one foot and grows a lightning
 * tree from it.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 right, up, fwd, pos; } MATRIX4;
typedef struct CollSurfaceInfo CollSurfaceInfo;
typedef struct { float opacity; char pad_04[0x1C]; } DECAL_CSRampConfig;
typedef struct { char pad_00[0x10]; } DECAL_CircleVolume;
typedef struct { char pad_00[0x78]; } LightningTreeConfig;

typedef struct {
    char pad_00[0xC4];
    float charge;                 /* 0xC4 */
    LightningTreeConfig tree[2];  /* 0xC8 */
    VEC3 footPos[2];              /* 0x1B8 */
} ShockRocketState;

typedef struct {
    char pad_00[0x58];
    ShockRocketState *state;      /* 0x58 */
} Moby;

extern DECAL_CSRampConfig D_L03_002965D0;
extern DECAL_CircleVolume D_L03_002965F0;
extern int D_L03_00296600;
extern void Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(int kind, MATRIX4 *matrix, const CollSurfaceInfo *surface, const DECAL_CSRampConfig *ramp, const DECAL_CircleVolume *circle, int flag, float scale);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby, const LightningTreeConfig *config);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ShockRocket_SpawnFootprint__FP4MobyP7MATRIX4PC15CollSurfaceInfob(Moby *moby, MATRIX4 *matrix, const CollSurfaceInfo *surface, int foot)
{
    ShockRocketState *state = moby->state;

    Footprint_Spawn__FiP7MATRIX4PC15CollSurfaceInfoPC18DECAL_CSRampConfigPC18DECAL_CircleVolumebf(
        D_L03_00296600, matrix, surface, &D_L03_002965D0, &D_L03_002965F0, 0,
        1.0f - (state->charge * -0.7f + 0.7f) * D_L03_002965D0.opacity);
    CopyVector(&state->footPos[foot], (const VEC3 *)&matrix->pos);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(moby, &state->tree[foot]);
}
