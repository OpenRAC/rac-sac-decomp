/* Begin__11ArenaPursue -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the pursuit from a standstill: clears the current speed and blends to the walk
 * animation.
 */

typedef struct AnimData AnimData;

typedef struct PursueParams {
    const AnimData *anim; /* 0x00 */
} PursueParams;

typedef struct PursueData {
    float speed; /* 0x00 */
} PursueData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    PursueData *data; /* 0x0C */
} ArenaStateMachine;

typedef struct ArenaPursue {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
    char pad_08[0xC];
    const PursueParams *params; /* 0x14 */
} ArenaPursue;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaPursue *self, const AnimData *anim, int restart, int loop, float time);

void Begin__11ArenaPursue(ArenaPursue *self)
{
    PursueData *data = self->machine->data;

    data->speed = 0.0f;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->params->anim, 0, 1, data->speed);
}
