/* Mine_KillElectricEffects__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and frees the electric arcs of a mine: the three fixed ones and the ones
 * whose number grows with the level of the weapon.
 */

typedef struct Electric_Data Electric_Data;

typedef struct {
    char pad_00[0x40];
    unsigned int level;         /* 0x40 */
    char pad_44[8];
    Electric_Data *arcs[3];     /* 0x4C */
    Electric_Data *bolts[8];    /* 0x58 */
} MineState;

typedef struct {
    char pad_00[0x58];
    MineState *state;           /* 0x58 */
} Moby;

extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(Electric_Data *data);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int GetBoltCount(const MineState *state)
{
    unsigned int limit = 3;

    return *Min(&state->level, &limit) + 5;
}

static __inline__ void KillElectric(Electric_Data **data)
{
    if (*data != 0) {
        Electric_Stop__FP13Electric_Data(*data);
        Electric_FreePooledData__FP13Electric_Data(*data);
        *data = 0;
    }
}

void Mine_KillElectricEffects__FP4Moby(Moby *self)
{
    MineState *state = self->state;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        KillElectric(&state->arcs[i]);
    }
    for (i = 0; i < GetBoltCount(state); i++) {
        KillElectric(&state->bolts[i]);
    }
}
