/* BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a bone orbiter on a moby in the first free slot of the pool, as long as
 * fewer than 13 were counted.
 */

typedef struct Moby Moby;
typedef struct BoneOrbiterConfig BoneOrbiterConfig;

typedef struct BoneOrbiter {
    char pad_00[0x30];
    Moby *moby;                     /* 0x30 */
} BoneOrbiter;

extern unsigned int D_L05_002039A0;
extern BoneOrbiter D_L05_00336CC0[14];
extern void Spawn__11BoneOrbiterP4MobyPC17BoneOrbiterConfig(BoneOrbiter *self, Moby *moby, const BoneOrbiterConfig *config);

void BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig(Moby *moby, const BoneOrbiterConfig *config)
{
    unsigned int i;

    if (D_L05_002039A0 < 13) {
        D_L05_002039A0++;
        for (i = 0; i < 14; i++) {
            if (D_L05_00336CC0[i].moby == 0)
                break;
        }
        if (i != 14)
            Spawn__11BoneOrbiterP4MobyPC17BoneOrbiterConfig(&D_L05_00336CC0[i], moby, config);
    }
}
