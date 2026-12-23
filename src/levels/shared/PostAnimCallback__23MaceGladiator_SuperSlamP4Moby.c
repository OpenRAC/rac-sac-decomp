/* PostAnimCallback__23MaceGladiator_SuperSlamP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the super slam is winding up, emits streaks around the head of the mace.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct STREAK_Config STREAK_Config;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    const STREAK_Config *config;    /* 0x14 */
} STREAK_SphereEmitter;

typedef struct ArenaBlackboard {
    int unk_00;                     /* 0x00 */
    unsigned char attackState;      /* 0x04 */
} ArenaBlackboard;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    ArenaBlackboard *blackboard;    /* 0x0C */
} ArenaStateMachine;

typedef struct SuperSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
} SuperSlam;

extern STREAK_SphereEmitter D_L03_00294D10;
extern int D_L03_00294CD8;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos,
                                                      unsigned int bone, int a, unsigned int b);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system,
                                                         const STREAK_SphereEmitter *emitter,
                                                         int count, float age, float step);

static __inline__ void VEC3_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void PostAnimCallback__23MaceGladiator_SuperSlamP4Moby(SuperSlam *self, Moby *moby)
{
    if (self->machine->blackboard->attackState == 1) {
        VEC3 pos;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 15, 1, 0);
        VEC3_Set(&D_L03_00294D10.center, pos.x, pos.y, pos.z);
        EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L03_00294CD8, &D_L03_00294D10, 5, 0.0f,
                                                     0.0f);
    }
}
