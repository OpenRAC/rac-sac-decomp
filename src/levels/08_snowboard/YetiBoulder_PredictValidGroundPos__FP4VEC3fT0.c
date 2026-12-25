/* YetiBoulder_PredictValidGroundPos__FP4VEC3fT0 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Predicts where Clank's vehicle will be after some frames and moves that point to a
 * valid place on the ground.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

extern struct Moby *g_cvPMoby;

extern void ClankVehicle_Predict__FPC4MobyP4VEC3i(const struct Moby *moby, VEC3 *out, int frames);
extern int VehicleSection_MakeValidPos__FP4VEC3ffT0(VEC3 *pos, float radius, float height, VEC3 *normal);

int YetiBoulder_PredictValidGroundPos__FP4VEC3fT0(VEC3 *pos, float frames, VEC3 *normal)
{
    ClankVehicle_Predict__FPC4MobyP4VEC3i(g_cvPMoby, pos, (int)frames);
    return VehicleSection_MakeValidPos__FP4VEC3ffT0(pos, 1.0f, 30.0f, normal);
}
