/* PlasmaWhipWave_PosArrayUpdated__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the whip wave to the average of the ten points it is made of.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct PlasmaWhipWaveState {
    char pad_00[0x64];
    VEC3 positions[10];                     /* 0x64 */
} PlasmaWhipWaveState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    PlasmaWhipWaveState *state;             /* 0x58 */
} Moby;

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddVec3(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void ScaleVec3(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void PlasmaWhipWave_PosArrayUpdated__FP4Moby(Moby *moby)
{
    PlasmaWhipWaveState *state = moby->state;
    int i;

    SetVec3(&moby->pos, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        AddVec3(&moby->pos, &state->positions[i]);
    }
    ScaleVec3(&moby->pos, 0.1f);
}
