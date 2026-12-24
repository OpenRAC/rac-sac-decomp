/* ChargeUpdate__24SpiderBot_FireChargeShotPC4VEC3 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the charging shot at the muzzle, turned the way the spider bot faces.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SpiderBotState SpiderBotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    SpiderBotState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_FireChargeShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x18];
    Moby *shot;                     /* 0x20 */
} SpiderBot_FireChargeShot;

extern void ArenaSpiderbotShot_UpdateCharge__FP4MobyPC4VEC3T1(Moby *shot, const VEC3 *position, const void *direction);

void ChargeUpdate__24SpiderBot_FireChargeShotPC4VEC3(SpiderBot_FireChargeShot *self, const VEC3 *position)
{
    if (self->shot != 0) {
        ArenaSpiderbotShot_UpdateCharge__FP4MobyPC4VEC3T1(self->shot, position, &self->machine->moby->forward);
    }
}
