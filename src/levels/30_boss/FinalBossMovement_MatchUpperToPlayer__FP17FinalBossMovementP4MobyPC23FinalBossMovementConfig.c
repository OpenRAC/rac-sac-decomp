/* FinalBossMovement_MatchUpperToPlayer__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the upper body towards the player.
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

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x00 */
} PLAYER;

typedef struct FinalBossMovement FinalBossMovement;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

extern PLAYER *g_pActivePlayer;

extern void FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const VEC2 *faceDir, const FinalBossMovementConfig *config);

void FinalBossMovement_MatchUpperToPlayer__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(FinalBossMovement *self, Moby *moby, const FinalBossMovementConfig *config)
{
    PLAYER *player = g_pActivePlayer;
    VEC2 dir;

    dir.x = player->matrix.pos.x - moby->matrix.pos.x;
    dir.y = player->matrix.pos.z - moby->matrix.pos.z;
    FinalBossMovement_MatchUpperToFaceDir__FP17FinalBossMovementP4MobyPC4VEC2PC23FinalBossMovementConfig(self, moby, &dir, config);
}
