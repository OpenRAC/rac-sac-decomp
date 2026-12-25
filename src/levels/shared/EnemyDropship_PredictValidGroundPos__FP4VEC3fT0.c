/* EnemyDropship_PredictValidGroundPos__FP4VEC3fT0 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Predicts where the player's vehicle will be after the given number of frames, keeps a
 * quarter of its sideways movement and moves the position onto the track. The result of the
 * first move onto the track is not used; that of the second is returned.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct MobyRef { Moby *moby; } MobyRef;

extern MobyRef g_cvPMoby;
extern void ClankVehicle_Predict__FPC4MobyP4VEC3i(const Moby *moby, VEC3 *out, int frames);
extern int VehicleSection_MakeValidPos__FP4VEC3ffT0(VEC3 *pos, float radius, float height, VEC3 *normal);

int EnemyDropship_PredictValidGroundPos__FP4VEC3fT0(VEC3 *out, float frames, VEC3 *normal)
{
    Moby *player = g_cvPMoby.moby;

    ClankVehicle_Predict__FPC4MobyP4VEC3i(player, out, (int)frames);
    VehicleSection_MakeValidPos__FP4VEC3ffT0(out, 1.0f, 30.0f, normal);
    out->x = player->pos.x + (out->x - player->pos.x) * 0.25f;
    return VehicleSection_MakeValidPos__FP4VEC3ffT0(out, 1.0f, 30.0f, normal);
}
