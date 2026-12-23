/* AttackTarget__29HenchbotCarnival_ChargeAttackP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the target when it is close to a point just in front of the charging
 * henchbot; returns whether it was hit.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct Moby {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} Moby;

typedef struct ChargeData {
    char pad_00[0x1C];
    unsigned char hit; /* 0x1C */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data; /* 0x0C */
} StateMachine;

typedef struct ChargeAttack {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} ChargeAttack;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int source, unsigned int attack, VEC4 *pos, const VEC4 *dir, Moby *attacker);

static __inline__ void PointAlong(VEC4 *out, float x, float y, float z, const VEC4 *dir, float distance)
{
    out->x = x + dir->x * distance;
    out->z = z + dir->z * distance;
    out->y = y;
}

int AttackTarget__29HenchbotCarnival_ChargeAttackP4Moby(ChargeAttack *self, Moby *moby)
{
    ChargeData *data = self->machine->data;
    VEC3 target;
    VEC4 hit;
    VEC2 delta;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    PointAlong(&hit, moby->pos.x, moby->pos.y, moby->pos.z, &moby->forward, 0.35f);
    hit.w = 1.0f;
    delta.x = hit.x - target.x;
    delta.y = hit.z - target.z;
    if (delta.x * delta.x + delta.y * delta.y <= 0.09f) {
        ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(0, 0xC1455728, 0xDB7E1A99, &hit, &moby->forward, moby);
        data->hit = 1;
        return 1;
    }
    return 0;
}
