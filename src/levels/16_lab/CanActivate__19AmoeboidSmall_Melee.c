/* CanActivate__19AmoeboidSmall_Melee -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the attack once its timer has run out, the enemy is in state 3 and the
 * common melee test agrees; the timer then restarts for the difficulty.
 */

typedef struct EnemyData {
    char pad_00[0x50];
    int field_50;                   /* 0x50 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_Melee {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x10];
    float timer;                    /* 0x18 */
} AmoeboidSmall_Melee;

extern float D_L16_002B7290[];

extern int CanActivate__16ConditionalMelee(void *self);
extern int LEVEL_GetDifficulty__Fv(void);

static __inline__ int IsZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

int CanActivate__19AmoeboidSmall_Melee(AmoeboidSmall_Melee *self)
{
    EnemyData *data = self->machine->moby->data;
    unsigned char ready = IsZero(self->timer);

    if (ready && data->field_50 == 3 && CanActivate__16ConditionalMelee(self)) {
        self->timer = D_L16_002B7290[LEVEL_GetDifficulty__Fv()];
        return 1;
    }
    return 0;
}
