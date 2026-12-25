/* End__17ExpatGondola_Fire -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the fire state: resets the aim and sets the delay before the next attack.
 */

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct ExpatData {
    char pad_00[0x94];
    float attackDelay;              /* 0x94 */
    char pad_98[0x44];
    QUAT aim;                       /* 0xDC */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Fire {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_Fire;

extern const QUAT D_L11_003C4130;

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void End__17ExpatGondola_Fire(ExpatGondola_Fire *self)
{
    ExpatData *data = self->machine->moby->data;

    data->aim = D_L11_003C4130;
    data->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 5.0f;
}
