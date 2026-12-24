/* Mine_ForceExplode__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Detonates the mine at once, with the blast radius of its level.
 */

typedef struct MineState {
    char pad_00[0x40];
    unsigned int level;             /* 0x40 */
} MineState;

typedef struct Moby {
    char pad_00[0x58];
    MineState *state;               /* 0x58 */
} Moby;

extern const float D_L03_002D76B8[];
extern void Mine_Detonate__FP4Mobyf(Moby *self, float radius);

void Mine_ForceExplode__FP4Moby(Moby *self)
{
    MineState *state = self->state;

    Mine_Detonate__FP4Mobyf(self, D_L03_002D76B8[state->level]);
}
