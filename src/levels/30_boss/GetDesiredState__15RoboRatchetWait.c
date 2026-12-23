/* GetDesiredState__15RoboRatchetWait -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state that follows waiting: a separate state while the suit is not
 * active, one of two others once the wait is over, else this state again.
 */

typedef struct EnemyState {
    const void *table;      /* 0x00 */
    struct Enemy *owner;    /* 0x04 */
    int unk_08;
} EnemyState;

typedef struct WaitData {
    int elapsed;            /* 0x00 */
    int duration;           /* 0x04 */
} WaitData;

typedef struct RoboRatchetVars {
    char pad_00[0x8];
    EnemyState field_08;
    EnemyState field_14;
    char pad_20[0x18];
    EnemyState noSuit;      /* 0x38 */
    char pad_44[0xB8];
    unsigned char suitActive; /* 0xFC */
    unsigned char suitActivating; /* 0xFD */
    unsigned char field_FE;
} RoboRatchetVars;

typedef struct Moby {
    char pad_00[0x58];
    RoboRatchetVars *vars;   /* 0x58 */
} Moby;

typedef struct Enemy {
    char pad_00[0xC];
    WaitData *data;         /* 0x0C */
    Moby *moby;             /* 0x10 */
} Enemy;

EnemyState *GetDesiredState__15RoboRatchetWait(EnemyState *self)
{
    WaitData *data = self->owner->data;
    RoboRatchetVars *vars = self->owner->moby->vars;

    if (!vars->suitActive)
        return &vars->noSuit;
    if (data->elapsed > data->duration) {
        if (vars->field_FE)
            return &vars->field_08;
        return &vars->field_14;
    }
    return self;
}
