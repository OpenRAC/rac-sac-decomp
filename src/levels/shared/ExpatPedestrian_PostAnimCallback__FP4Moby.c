/* ExpatPedestrian_PostAnimCallback__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the laser from the gun of the pedestrian when a shot is due, then runs the
 * callbacks of its status effects.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct EffectCallbackManager {
    struct EffectCallback *root;    /* 0x00 */
} EffectCallbackManager;

typedef struct PedestrianState {
    char pad_00[0x6C];
    int shotState;                  /* 0x6C, 1 when a shot is due, 2 once it is fired */
    char pad_70[0x28];
    EffectCallbackManager effects;  /* 0x98 */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x58];
    PedestrianState *state;         /* 0x58 */
    char pad_5C[0x1F];
    unsigned char group;            /* 0x7B */
} Moby;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone,
    int a, int b);
extern void ExpatShared_EmitLaser__FPC4VEC3T0UiUi(const VEC3 *pos, const VEC3 *direction, unsigned int troupe,
    unsigned int group);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *manager, Moby *moby);

void ExpatPedestrian_PostAnimCallback__FP4Moby(Moby *self)
{
    PedestrianState *state = self->state;

    if (state->shotState == 1) {
        VEC3 pos;
        MATRIX4 gun;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 0x14, 1, 0);
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &gun, 0xD, 1, 0);
        ExpatShared_EmitLaser__FPC4VEC3T0UiUi(&pos, (const VEC3 *)&gun.row[0], 0xE7E357DC, self->group);
        state->shotState = 2;
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
