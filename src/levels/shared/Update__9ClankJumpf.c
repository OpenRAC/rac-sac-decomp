/* Update__9ClankJumpf -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While Clank still rises, notes that the jump button was let go and from then on
 * reduces the lift; then runs the update shared with the fall.
 */

typedef struct PadState {
    char pad_00[0x14];
    unsigned int held;              /* 0x14 */
    unsigned int pressed;           /* 0x18 */
} PadState;

typedef struct Fall {
    int unk_00;
} Fall;

typedef struct PLAYER {
    char pad_0000[0x80];
    PadState pad;                   /* 0x0080 */
    char pad_009C[0x14];
    float verticalSpeed;            /* 0x00B0 */
    char pad_00B4[0xAE4];
    Fall fall;                      /* 0x0B98 */
    char pad_0B9C[0x620];
    float lift;                     /* 0x11BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct ClankJump {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    float released;                 /* 0x0C */
} ClankJump;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;     /* 0x42 */
} GlobalVars;

typedef struct StrafeAnimations StrafeAnimations;

extern GlobalVars *pGV;
extern const StrafeAnimations D_L01_002AB498;
extern void SharedUpdate__4FallfPC16StrafeAnimations(Fall *self, float dt, const StrafeAnimations *anims);

void Update__9ClankJumpf(ClankJump *self, float dt)
{
    PLAYER *player = self->machine->player;
    const PadState *pad = &player->pad;

    if (player->verticalSpeed > 0.0f) {
        unsigned int held = pad->held;

        if (!(held & 0x80) && !(pGV->altControls && (held & 0x100)))
            self->released = 1.0f;
        if (self->released != 0.0f) {
            player->lift -= 0.000155f;
            if (player->lift < 0.0f)
                player->lift = 0.0f;
        }
    }
    SharedUpdate__4FallfPC16StrafeAnimations(&player->fall, dt, &D_L01_002AB498);
}
