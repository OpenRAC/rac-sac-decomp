/* FinalBossMovement_MatchUpperToPos__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the upper body towards a point on the ground.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct FinalBossMovement FinalBossMovement;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

extern void FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const VEC2 *faceDir, const FinalBossMovementConfig *config);

void FinalBossMovement_MatchUpperToPos__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const VEC2 *pos, const FinalBossMovementConfig *config)
{
    VEC2 dir;

    dir.x = pos->x - moby->matrix.pos.x;
    dir.y = pos->y - moby->matrix.pos.z;
    FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(self, moby, &dir, config);
}
