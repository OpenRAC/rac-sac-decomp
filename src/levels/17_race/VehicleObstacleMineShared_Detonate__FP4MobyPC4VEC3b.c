/* VehicleObstacleMineShared_Detonate__FP4MobyPC4VEC3b -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether something close to the mine sets it off. On request the player's boat
 * does not count while it rides on its hydrofoils.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    void *collision;   /* 0x20 */
    char pad_24[0xC];
    unsigned int hash; /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
} Moby;

extern Moby *g_cvPMoby;
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max,
    const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int ClankHoverBoat_IsHydrofoiling__FP4Moby(Moby *boat);

int VehicleObstacleMineShared_Detonate__FP4MobyPC4VEC3b(Moby *self, const VEC3 *pos, int ignoreHydrofoil)
{
    Moby *found[32];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, pos, 0.5f,
        0x29, 1, 0xAE3E, 1);
    int i;

    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->collision && moby != self && moby->type->hash != 0x4A2302D2 && moby->type->hash != 0xA8B877EB) {
            if (!ignoreHydrofoil || moby != g_cvPMoby || !ClankHoverBoat_IsHydrofoiling__FP4Moby(moby)) {
                return 1;
            }
        }
    }
    return 0;
}
