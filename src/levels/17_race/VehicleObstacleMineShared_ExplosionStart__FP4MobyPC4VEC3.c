/* VehicleObstacleMineShared_ExplosionStart__FP4MobyPC4VEC3 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts the explosion timer of the mine and creates its four splashes at the
 * given position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SplashParams {
    int unk_00[6];
} SplashParams; /* 0x18 */

typedef struct Moby {
    char pad_00[0x70];
    float timer; /* 0x70 */
} Moby;

extern const SplashParams D_L17_00231220[4];

extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC3 *pos, const SplashParams *params, int count);

void VehicleObstacleMineShared_ExplosionStart__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos)
{
    unsigned int i;

    moby->timer = 0.0f;
    for (i = 0; i < 4; i++) {
        Splash_Create__FPC4VEC3PC12SplashParamsi(pos, &D_L17_00231220[i], 1);
    }
}
