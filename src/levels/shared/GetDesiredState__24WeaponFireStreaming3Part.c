/* GetDesiredState__24WeaponFireStreaming3Part -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the closing animation once the weapon stops firing, then lets the
 * machine choose the next state; begins again when that choice is this state,
 * and waits for the closing animation before going to the follow-up state.
 */

typedef struct PLAYER {
    char pad_000[0x268];
    unsigned int flags;       /* 0x268 */
    char pad_26C[0x16C];
    unsigned int currentAnim; /* 0x3D8 */
} PLAYER;

typedef struct WeaponFireStreaming3PartConfig {
    unsigned int blend;       /* 0x00 */
    unsigned int startAnim;   /* 0x04 */
    unsigned int startNext;   /* 0x08 */
    unsigned int endAnim;     /* 0x0C */
    unsigned int endNext;     /* 0x10 */
    int mode;                 /* 0x14 */
    int weaponState;          /* 0x18 */
} WeaponFireStreaming3PartConfig;

typedef struct FireData {
    unsigned char ending;     /* 0x00 */
} FireData;

typedef struct WeaponStateMachine {
    char pad_00[0x0C];
    FireData *data;           /* 0x0C */
    PLAYER *player;           /* 0x10 */
} WeaponStateMachine;

typedef struct VirtualCall {
    short delta;
    short index;
    int (*call)(void *self);
} VirtualCall;

typedef struct VirtualAction {
    short delta;
    short index;
    void (*call)(void *self);
} VirtualAction;

typedef struct StateVTable {
    VirtualCall unk_00[2];
    VirtualCall canActivate;  /* 0x10 */
    VirtualCall unk_18;
    VirtualAction begin;      /* 0x20 */
} StateVTable;

typedef struct WeaponFireStreaming3Part {
    int unk_00;
    WeaponStateMachine *machine;                  /* 0x04 */
    StateVTable *vtable;                          /* 0x08 */
    WeaponFireStreaming3PartConfig *config;       /* 0x0C */
    struct WeaponFireStreaming3Part *followUp;    /* 0x10 */
} WeaponFireStreaming3Part;

extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(PLAYER *player, unsigned int anim, unsigned int next, unsigned int blend, float time, float blendTime);
extern WeaponFireStreaming3Part *GetDesiredStateDefault__12StateMachine(WeaponStateMachine *machine);

WeaponFireStreaming3Part *GetDesiredState__24WeaponFireStreaming3Part(WeaponFireStreaming3Part *self)
{
    PLAYER *player = self->machine->player;
    FireData *data = self->machine->data;
    WeaponFireStreaming3Part *next;

    if (!data->ending) {
        if (!self->vtable->canActivate.call((char *)self + self->vtable->canActivate.delta)) {
            data->ending = 1;
            player->flags |= 1;
            SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(player, self->config->endAnim, self->config->endNext, self->config->blend, 0.0f, 0.1f);
        }
    }
    if (data->ending) {
        next = GetDesiredStateDefault__12StateMachine(self->machine);
        if (next == self) {
            self->vtable->begin.call((char *)self + self->vtable->begin.delta);
        } else if (player->currentAnim == self->config->endNext || next != self->followUp) {
            player->flags |= 1;
            return next;
        }
    }
    return self;
}
