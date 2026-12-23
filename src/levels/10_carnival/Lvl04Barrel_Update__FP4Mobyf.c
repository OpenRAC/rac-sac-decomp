/* Lvl04Barrel_Update__FP4Mobyf -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Speeds up and rolls the barrel until it reaches its end trigger, then blows
 * it up and removes it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct BarrelState {
    char pad_00[0x1C];
    const void *endTrigger;         /* 0x1C */
    char pad_20[0x60];
    float speed;                    /* 0x80 */
} BarrelState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BarrelState *state;             /* 0x58 */
} Moby;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Lvl04Barrel_Steer__FP4Moby(Moby *moby);
extern void Lvl04Barrel_HitClank__FP4Moby(Moby *moby);
extern void Lvl04Barrel_Roll__FP4Moby(Moby *moby);
extern void Lvl04Barrel_Moved__FP4Moby(Moby *moby);
extern void Lvl04Barrel_Asplode__FP4Moby(Moby *moby);

void Lvl04Barrel_Update__FP4Mobyf(Moby *self, float dt)
{
    BarrelState *state;

    switch (self->mode) {
    case 0:
        break;
    case 1:
    case 2:
        state = self->state;
        state->speed += 0.02f;
        if (state->speed > 0.3f)
            state->speed = 0.3f;
        Lvl04Barrel_Steer__FP4Moby(self);
        Lvl04Barrel_HitClank__FP4Moby(self);
        Lvl04Barrel_Roll__FP4Moby(self);
        Lvl04Barrel_Moved__FP4Moby(self);
        if (state->endTrigger != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->endTrigger, &self->pos))
            self->mode = 3;
        break;
    case 3:
        Lvl04Barrel_Asplode__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
