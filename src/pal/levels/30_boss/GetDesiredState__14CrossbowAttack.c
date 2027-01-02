/* GetDesiredState__14CrossbowAttack -- 144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Stays in this attack until its second shot has ended, or leaves at once for
 * the state stored at 0x38 of the boss when the boss's suit is not active.
 */

struct Moby;

typedef struct CrossbowData {
    struct Moby *shot;          /* 0x00 */
    float speed;                /* 0x04 */
    char pad_08[0xC];
    int shotCount;              /* 0x14 */
    int delay;                  /* 0x18 */
} CrossbowData;

typedef struct AttackContext {
    char pad_00[0xC];
    CrossbowData *data;         /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} AttackContext;

struct CrossbowAttack;

typedef struct CrossbowAttackVtbl {
    char pad_00[0x78];
    short start_delta;          /* 0x78 */
    short start_index;
    void (*start)(struct CrossbowAttack *self);     /* 0x7C */
} CrossbowAttackVtbl;

typedef struct CrossbowAttack {
    char pad_00[4];
    AttackContext *context;     /* 0x04 */
    CrossbowAttackVtbl *vtbl;   /* 0x08 */
} CrossbowAttack;

typedef struct RoboRatchetState {
    char pad_00[0x38];
    CrossbowAttack state_38;    /* 0x38 */
    char pad_44[0xB8];
    unsigned char suitActive;   /* 0xFC */
} RoboRatchetState;

typedef struct Moby {
    char pad_00[0x58];
    RoboRatchetState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

CrossbowAttack *GetDesiredState__14CrossbowAttack(CrossbowAttack *self)
{
    CrossbowData *data = self->context->data;
    RoboRatchetState *state = self->context->moby->state;

    if (!state->suitActive) {
leave:
        return &state->state_38;
    }
    if (data->shot != 0 && (data->shot->flags & 6)) {
        data->shotCount++;
        if (data->shotCount >= 2) {
            goto leave;
        }
        data->delay = 7;
        self->vtbl->start((CrossbowAttack *)((char *)self + self->vtbl->start_delta));
    }
    return self;
}
