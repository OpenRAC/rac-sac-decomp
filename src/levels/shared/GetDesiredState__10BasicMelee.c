/* GetDesiredState__10BasicMelee -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the melee state while its attack animation plays or the target is in
 * range, otherwise asks for the follow-up state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct MeleeData {
    char pad_00[8];
    unsigned int targetId; /* 0x08 */
} MeleeData;

typedef struct StateMachine {
    char pad_00[0xC];
    MeleeData *data; /* 0x0C */
    Moby *moby;      /* 0x10 */
} StateMachine;

typedef struct BasicMeleeConfig {
    int attackAnim; /* 0x00 */
    char pad_04[0x14];
    float range; /* 0x18 */
    char pad_1C[0x14];
    unsigned char finishAttack; /* 0x30 */
} BasicMeleeConfig;

typedef struct BasicMelee {
    int unk_00;
    StateMachine *machine;    /* 0x04 */
    void *vtable;             /* 0x08 */
    BasicMeleeConfig *config; /* 0x0C */
    struct BasicMelee *next;  /* 0x10 */
} BasicMelee;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

static __inline__ BasicMelee *CheckRange(BasicMelee *self, MeleeData *data)
{
    Moby *moby = self->machine->moby;
    VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(data->targetId);
    float dx = target->x - moby->pos.x;
    float dz = target->z - moby->pos.z;

    if (dx * dx + dz * dz >= self->config->range * self->config->range) {
        self = self->next;
    }
    return self;
}

BasicMelee *GetDesiredState__10BasicMelee(BasicMelee *self)
{
    MeleeData *data = self->machine->data;

    if (self->config->finishAttack && MOBY_GetMobyAnim__FPC4Moby(self->machine->moby) == self->config->attackAnim) {
        return self;
    }
    return CheckRange(self, data);
}
