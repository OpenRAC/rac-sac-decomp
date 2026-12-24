/* ChargeStart__24SpiderBot_FireChargeShotPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the charging shot at the muzzle and, when there is one, starts the
 * charging sound.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SpiderBotState {
    char pad_000[0x464];
    unsigned int chargeSound;       /* 0x464 */
} SpiderBotState;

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

extern SOUND_ASSET_HANDLE D_L03_003D7DF0;

extern Moby *ArenaSpiderbotShot_StartCharge__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *position, const void *direction);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int flag, float range, unsigned char channel, int loop);

void ChargeStart__24SpiderBot_FireChargeShotPC4VEC3(SpiderBot_FireChargeShot *self, const VEC3 *position)
{
    Moby *moby = self->machine->moby;
    SpiderBotState *state = moby->state;

    self->shot = ArenaSpiderbotShot_StartCharge__FP4MobyPC4VEC3T1(moby, position, &moby->forward);
    if (self->shot != 0) {
        state->chargeSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D7DF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
