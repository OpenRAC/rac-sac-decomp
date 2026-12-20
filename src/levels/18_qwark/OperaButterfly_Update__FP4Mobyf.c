/* OperaButterfly_Update__FP4Mobyf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts one update of the butterfly and advances its state machine.
 * Adapted from rac-sac-decomp src/levels/16_lab/Begin__10Drone_Fire.c.
 */

typedef struct ButterflyData {
    char pad_00[0x38];          /* 0x00: state machine sits at +0x38 */
} ButterflyData;

typedef struct ButterflyMoby {
    char pad_00[0x58];
    ButterflyData *data;        /* 0x58 */
} ButterflyMoby;

extern int D_L18_002141E4;
extern void Update__12StateMachinef(void *machine, float dt);

void OperaButterfly_Update__FP4Mobyf(ButterflyMoby *moby, float dt)
{
    D_L18_002141E4 = D_L18_002141E4 + 1;
    Update__12StateMachinef((char *)moby->data + 0x38, dt);
}
