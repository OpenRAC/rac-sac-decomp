/* PostAnimCallback__23ExpatGondola_ChargeShotP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the shot as fired once the shooting animation has reached its frame,
 * and lengthens the enemy's attack delay.
 * The position of the muzzle is fetched but not used, as in the original.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct ExpatGondolaContent {
    char pad_00[0x98];
    float attackDelay;              /* 0x98 */
} ExpatGondolaContent;

struct Moby {
    char pad_00[0x58];
    ExpatGondolaContent *content;   /* 0x58 */
};

typedef struct ChargeShotData {
    unsigned char fired;            /* 0x00 */
    char pad_01[3];
    unsigned int substate;          /* 0x04 */
} ChargeShotData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeShotData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_ChargeShot {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    void *desired;                  /* 0x0C */
} ExpatGondola_ChargeShot;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *position,
                                                      unsigned int bone, int unk_3, int unk_4);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void PostAnimCallback__23ExpatGondola_ChargeShotP4Moby(ExpatGondola_ChargeShot *self, Moby *moby)
{
    ChargeShotData *data = self->machine->data;
    ExpatGondolaContent *content = moby->content;

    if (!data->fired && data->substate == 1) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 56.0f / 30.0f) {
            VEC3 muzzle;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &muzzle, 0x14, 1, 0);
            data->fired = 1;
            content->attackDelay += MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 25.0f;
        }
    }
}
