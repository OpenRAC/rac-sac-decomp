/* Enter__24GCP_MegaBlasterFireStateP16GiantClankPlayer -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entering the mega-blaster fire state: makes it the active state of the
 * player's state machine, starts the fire animation blend and copies the
 * state's 0x1C-byte parameter block into the player.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1768F0.c.
 */

struct GiantClankPlayer;
struct State;
struct StateMachine;

typedef struct {
    char bytes[0x18];
    unsigned int tail;
} MegaBlasterParams;

extern MegaBlasterParams D_L05_002381D8;
extern void SetActiveState__12StateMachineP5State(struct StateMachine *sm, struct State *state);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(struct GiantClankPlayer *gcp, int anim, float a, float b);

void Enter__24GCP_MegaBlasterFireStateP16GiantClankPlayer(void *self, struct GiantClankPlayer *gcp)
{
    SetActiveState__12StateMachineP5State((struct StateMachine *)((char *)gcp + 0xBC8),
                                          (struct State *)((char *)gcp + 0xC18));
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(gcp, 0x19, 0.0f, 0.15000000596046448f);
    *(MegaBlasterParams *)((char *)gcp + 0xB70) = D_L05_002381D8;
}
