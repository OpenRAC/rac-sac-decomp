/* Update__9QwarkJumpf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one frame of a jump: once the button is let go on the way up, the lift
 * fades out. The movement itself is that of a fall.
 */

typedef struct StateMachine StateMachine;

typedef struct State {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Control {
    char pad_00[0x14];
    unsigned int held;                      /* 0x14 */
} Control;

typedef struct Qwark {
    char pad_000[0x80];
    Control control;                        /* 0x80 */
    char pad_098[0x18];
    float verticalSpeed;                    /* 0xB0 */
    char pad_0B4[0xAB4 - 0xB4];
    float lift;                             /* 0xAB4 */
    char pad_AB8[0x2C];
    State fall;                             /* 0xAE4 */
} Qwark;

struct StateMachine {
    char pad_00[0xC];
    unsigned char *jumpReleased;            /* 0x0C */
    Qwark *owner;                           /* 0x10 */
};

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;             /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

extern void SharedUpdate__9QwarkFallf(State *self, float dt);

void Update__9QwarkJumpf(State *self, float dt)
{
    Qwark *owner = self->machine->owner;
    Control *control = &owner->control;

    if (owner->verticalSpeed > 0.0f) {
        unsigned char *jumpReleased = self->machine->jumpReleased;

        if (!(control->held & 0x80) && (pGV->altControls == 0 || !(control->held & 0x100))) {
            *jumpReleased = 1;
        }
        if (*jumpReleased) {
            owner->lift -= 0.024f * (1.0f / 60.0f);
            if (owner->lift < 0.0f) {
                owner->lift = 0.0f;
            }
        }
    }
    SharedUpdate__9QwarkFallf(&owner->fall, dt);
}
