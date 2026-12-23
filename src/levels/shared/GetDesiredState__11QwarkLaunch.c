/* GetDesiredState__11QwarkLaunch -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves on to the landing state once a value of Qwark is negative and that state can be
 * activated; otherwise keeps the current state.
 */

struct StateMachine {
    unsigned char pad_00[0x10];     /* 0x00 */
    struct Qwark *qwark;            /* 0x10 */
};

struct State {
    unsigned char pad_00[4];        /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
};

struct Qwark {
    unsigned char pad_00[0xB0];     /* 0x000 */
    float field_B0;                 /* 0x0B0 */
    unsigned char pad_B4[0xA54];    /* 0x0B4 */
    struct State postJump;          /* 0xB08 */
};

extern int CanActivate__13QwarkPostJump(struct State *self);

struct State *GetDesiredState__11QwarkLaunch(struct State *self)
{
    struct Qwark *qwark = self->machine->qwark;

    if (qwark->field_B0 < 0.0f && CanActivate__13QwarkPostJump(&qwark->postJump))
        return &qwark->postJump;
    return self;
}
