/* CanActivate__11ArenaPursue -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the target is close enough to be pursued; the range differs once the
 * pursuit is the active state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct PursueParams {
    int unk_00;
    float startRange; /* 0x04 */
    float keepRange;  /* 0x08 */
} PursueParams;

typedef struct ArenaPursue {
    int unk_00;
    struct ArenaStateMachine *machine; /* 0x04 */
    char pad_08[0xC];
    const PursueParams *params; /* 0x14 */
} ArenaPursue;

typedef struct ArenaStateMachine {
    int unk_00;
    ArenaPursue *current; /* 0x04 */
    char pad_08[8];
    Moby *moby; /* 0x10 */
} ArenaStateMachine;

extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int index, const VEC3 *pos);

static __inline__ int IsWithin(float distSq, float range)
{
    return distSq <= range * range;
}

int CanActivate__11ArenaPursue(ArenaPursue *self)
{
    float distSq = ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(0, &self->machine->moby->pos);

    if (self->machine->current == self)
        return IsWithin(distSq, self->params->keepRange);
    return IsWithin(distSq, self->params->startRange);
}
