/* Enter__14GCP_DeathStateP16GiantClankPlayer -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entry step of the giant Clank death state: copies a 28-byte setup block
 * into the player, starts the blend animation, then activates the state.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_177148.c.
 */

struct Blk {
    int w[7];
};

struct GCP {
    char pad_000[0xB70];
    struct Blk f_B70;
    char pad_B8C[0x3C];
    char sm_BC8[0x14];
};

typedef struct DeathState {
    char pad_00[0x1];
} DeathState;

extern struct Blk D_L05_00238340;

extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(struct GCP *o, int anim, float a, float b);
extern void SetActiveState__12StateMachineP5State(void *sm, void *state);

void Enter__14GCP_DeathStateP16GiantClankPlayer(DeathState *self, struct GCP *o)
{
    o->f_B70 = D_L05_00238340;
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(o, 5, 0.0f, 0.15f);
    SetActiveState__12StateMachineP5State(o->sm_BC8, (char *)o + 0xBDC);
}
