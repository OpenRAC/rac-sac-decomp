/* Init__10NinjaDeathPC17BasicGetHitConfigP5State -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the death state of the ninja: clears the byte at 0x18 and hands the rest to
 * the common hit state.
 */

typedef struct State State;
typedef struct BasicGetHitConfig BasicGetHitConfig;

typedef struct NinjaDeath {
    char pad_00[0x18];
    unsigned char field_18;                 /* 0x18 */
} NinjaDeath;

extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(NinjaDeath *self, const BasicGetHitConfig *config, State *nextState);

void Init__10NinjaDeathPC17BasicGetHitConfigP5State(NinjaDeath *self, const BasicGetHitConfig *config, State *nextState)
{
    self->field_18 = 0;
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(self, config, nextState);
}
