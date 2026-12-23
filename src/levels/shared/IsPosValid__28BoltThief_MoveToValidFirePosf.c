/* IsPosValid__28BoltThief_MoveToValidFirePosf -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the thief can fire from where it stands: the target is in range
 * and in front of it, no delay is pending and the line of sight is clear.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct BoltThiefContent {
    char pad_00[0xC9];
    unsigned char unk_C9;             /* +0xC9 */
    char pad_CA[2];
    float unk_CC;                     /* +0xCC */
} BoltThiefContent;

typedef struct Moby {
    MATRIX4 matrix;                   /* +0x00 */
    char pad_40[0x18];
    BoltThiefContent *content;        /* +0x58 */
} Moby;

typedef struct FirePosParams {
    char pad_00[8];
    float minDot;                     /* +0x08 */
    char pad_0C[4];
    VEC3 offset;                      /* +0x10 */
    char pad_1C[4];
    unsigned char unk_20;             /* +0x20 */
    unsigned char unk_21;             /* +0x21 */
} FirePosParams;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_MoveToValidFirePos {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
    char pad_08[8];
    const FirePosParams *params;      /* +0x10 */
} BoltThief_MoveToValidFirePos;

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const VEC4 *pos, VEC2 *dir);
extern int BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(Moby *moby, const VEC3 *offset, int flag);

int IsPosValid__28BoltThief_MoveToValidFirePosf(BoltThief_MoveToValidFirePos *self, float range)
{
    Moby *moby = self->machine->moby;
    BoltThiefContent *content = moby->content;
    VEC2 dir;

    if (ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &moby->matrix.pos, &dir) > range)
        return 0;
    if (dir.x * moby->matrix.forward.x + dir.y * moby->matrix.forward.z < self->params->minDot)
        return 0;
    if (self->params->unk_20 && !content->unk_C9 && content->unk_CC > 0.0f)
        return 0;
    return BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(self->machine->moby, &self->params->offset, self->params->unk_21);
}
