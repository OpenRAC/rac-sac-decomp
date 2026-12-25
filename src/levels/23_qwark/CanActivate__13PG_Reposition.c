/* CanActivate__13PG_Reposition -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the reposition state may start: the value at 0x11C of the
 * enemy state is below 5, the target is inside the owner's triggers and the owner
 * has no line of sight to it.
 */

typedef struct VEC3 VEC3;

typedef struct {
    char pad_00[0x28];
    void *triggers;             /* 0x28 */
    char pad_2C[0x08];
    unsigned int target;        /* 0x34 */
    char pad_38[0xE4];
    float unk_11C;              /* 0x11C */
} EnemyState;

typedef struct {
    char pad_00[0x58];
    EnemyState *state;          /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} PG_Reposition;

typedef struct {
    unsigned char value;        /* 0x00 */
} Flag;

extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const void *triggers, const VEC3 *pos);
extern long long CheckLOS__13PG_Reposition(PG_Reposition *self);

static __inline__ Flag IsTargetHidden(PG_Reposition *self)
{
    Flag hidden;

    hidden.value = !CheckLOS__13PG_Reposition(self);
    return hidden;
}

int CanActivate__13PG_Reposition(PG_Reposition *self)
{
    EnemyState *state = self->machine->moby->state;
    int result;

    if (state->unk_11C >= 5.0f) {
        return 0;
    }
    result = 0;
    if (TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(state->triggers,
                                                            ENEMYTARGET_GetTargetPos__FUi(state->target))) {
        result = IsTargetHidden(self).value;
    }
    return result;
}
