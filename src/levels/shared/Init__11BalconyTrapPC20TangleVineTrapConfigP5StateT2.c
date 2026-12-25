/* Init__11BalconyTrapPC20TangleVineTrapConfigP5StateT2 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the state that follows the trap and sets up the vine trap it is
 * built on.
 */

typedef struct TangleVineTrapConfig TangleVineTrapConfig;
typedef struct State State;

typedef struct BalconyTrap {
    char pad_00[0x14];
    State *exitState; /* 0x14 */
} BalconyTrap;

extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(void *self, const TangleVineTrapConfig *config, State *next);

void Init__11BalconyTrapPC20TangleVineTrapConfigP5StateT2(BalconyTrap *self, const TangleVineTrapConfig *config, State *next, State *exitState)
{
    self->exitState = exitState;
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(self, config, next);
}
