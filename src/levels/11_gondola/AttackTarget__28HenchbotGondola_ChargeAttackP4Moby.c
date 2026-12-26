/* AttackTarget__28HenchbotGondola_ChargeAttackP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the target if it is close to a point just ahead of the charging enemy.
 * Returns whether it was hit.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct ChargeData {
    char pad_00[0x1C];
    unsigned char emitPending;              /* 0x1C */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data;                       /* 0x0C */
} StateMachine;

typedef struct ChargeAttack {
    int field_00;
    StateMachine *machine;                  /* 0x04 */
} ChargeAttack;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

/* The x and z of the point the given distance ahead in a direction. */
static __inline__ void PointAhead(VEC4 *out, float x, float z, const VEC4 *direction, float distance)
{
    out->x = x + direction->x * distance;
    out->z = z + direction->z * distance;
}

int AttackTarget__28HenchbotGondola_ChargeAttackP4Moby(ChargeAttack *self, Moby *moby)
{
    ChargeData *data = self->machine->data;
    VEC3 target;
    VEC4 pos;
    VEC2 delta;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    PointAhead(&pos, moby->pos.x, moby->pos.z, &moby->forward, 0.35f);
    pos.y = moby->pos.y;
    pos.w = 1.0f;
    delta.x = pos.x - target.x;
    delta.y = pos.z - target.z;
    if (delta.x * delta.x + delta.y * delta.y <= 0.09f) {
        ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, 2.0f, 2, 2, &pos, &moby->forward, moby);
        data->emitPending = 1;
        return 1;
    } else {
        return 0;
    }
}
