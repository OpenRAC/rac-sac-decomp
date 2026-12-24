/* End__24SpiderBot_FireChargeShot -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a shot that is still charging and stops its sound.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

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

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_StopSound__FUi(unsigned int handle);

void End__24SpiderBot_FireChargeShot(SpiderBot_FireChargeShot *self)
{
    SpiderBotState *state = self->machine->moby->state;

    if (self->shot != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->shot, 1, 1, 1);
        self->shot = 0;
        MOBY_StopSound__FUi(state->chargeSound);
    }
}
