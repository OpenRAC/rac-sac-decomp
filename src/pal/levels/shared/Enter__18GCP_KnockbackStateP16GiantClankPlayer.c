/* Enter__18GCP_KnockbackStateP16GiantClankPlayer -- 168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entering the knockback state copies the default 28-byte parameter block
 * into the player, starts the knockback animation blend, sets the state
 * machine to the knockback state, sets the timer and marks the state.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_177048.c.
 */

typedef struct Params {
    int w[7];
} Params;

extern Params D_L05_00238198;
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(void *player, int anim, float a, float b);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);

void Enter__18GCP_KnockbackStateP16GiantClankPlayer(char *self, char *player)
{
    *(Params *)(player + 0xB70) = D_L05_00238198;
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x13, 0.0f, 0.15f);
    SetActiveState__12StateMachineP5State(player + 0xBC8, player + 0xBDC);
    *(float *)(player + 0xAE0) = 50.0f;
    *(int *)(self + 0x10) = 12;
}
