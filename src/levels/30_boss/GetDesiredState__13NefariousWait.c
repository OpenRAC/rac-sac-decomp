/* GetDesiredState__13NefariousWait -- 88 bytes.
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

typedef struct NefariousVars {
    char pad_00[0x8];
    EnemyState field_08;
    EnemyState field_14;
    char pad_20[0xC];
    EnemyState noSuit;      /* 0x2C */
    char pad_38[0x48];
    unsigned char suitActive; /* 0x80 */
    unsigned char suitActivating; /* 0x81 */
    char pad_82[0x6];
    unsigned char field_88;
} NefariousVars;

typedef struct Moby {
    char pad_00[0x58];
    NefariousVars *vars;     /* 0x58 */
} Moby;

typedef struct Enemy {
    char pad_00[0xC];
    WaitData *data;         /* 0x0C */
    Moby *moby;             /* 0x10 */
} Enemy;

EnemyState *GetDesiredState__13NefariousWait(EnemyState *self)
{
    WaitData *data = self->owner->data;
    NefariousVars *vars = self->owner->moby->vars;

    if (!vars->suitActive)
        return &vars->noSuit;
    if (data->elapsed > data->duration) {
        if (vars->field_88)
            return &vars->field_08;
        return &vars->field_14;
    }
    return self;
}
