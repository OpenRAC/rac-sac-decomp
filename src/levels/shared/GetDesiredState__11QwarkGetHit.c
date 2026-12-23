/* GetDesiredState__11QwarkGetHit -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state to follow a hit reaction: near the end of the animation any
 * state but idle may take over, otherwise a fall or the default state.
 */

typedef struct Moby {
    char pad_00[0x48];
    char *mixer;                            /* 0x48 */
} Moby;

typedef struct StateMachine StateMachine;

typedef struct State {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Qwark {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xACC - 0x264];
    State idle;                             /* 0xACC */
    char pad_AD8[0xC];
    State fall;                             /* 0xAE4 */
} Qwark;

struct StateMachine {
    char pad_00[0xC];
    void *shared;                           /* 0x0C */
    Qwark *owner;                           /* 0x10 */
};

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern int CanActivate__9QwarkFall(State *self);

State *GetDesiredState__11QwarkGetHit(State *self)
{
    Qwark *owner = self->machine->owner;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(owner->moby);

    if (!ANIM_IsBlending__FPC10ANIM_Mixer(owner->moby->mixer) && time > 25.0f / 30.0f) {
        State *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next != &owner->idle) {
            return next;
        }
    }
    if (CanActivate__9QwarkFall(&owner->fall)) {
        return &owner->fall;
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(owner->moby, 1)) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
