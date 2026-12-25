/* GetDesiredState__13ArenaPlayAnim -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the behaviour until its animation or its time is over, then returns the
 * default state of the machine. If that is this behaviour again, it is ended,
 * begun again and its animation is started.
 */

struct AnimData;

typedef struct ArenaPlayAnimConfig {
    const struct AnimData *anim;     /* 0x00 */
    float duration;                  /* 0x04 */
    char pad_08[0x1];
    unsigned char timed;             /* 0x09 */
    unsigned char hasRepeatAnim;     /* 0x0A */
    const struct AnimData *repeatAnim; /* 0x0C */
} ArenaPlayAnimConfig;

typedef struct PlayAnimData {
    char pad_00[0x10];
    float time;                      /* 0x10 */
    unsigned char done;              /* 0x14 */
} PlayAnimData;

typedef struct StateMachine {
    char pad_00[0xC];
    PlayAnimData *data;              /* 0x0C */
} StateMachine;

typedef struct VirtualMethod {
    short offset;                    /* 0x00 */
    void (*call)(void *self);        /* 0x04 */
} VirtualMethod;

typedef struct ArenaPlayAnim {
    char pad_00[0x4];
    StateMachine *machine;           /* 0x04 */
    const VirtualMethod *vtable;     /* 0x08 */
    char pad_0C[0x4];
    const ArenaPlayAnimConfig *config; /* 0x10 */
} ArenaPlayAnim;

extern ArenaPlayAnim *GetDesiredStateDefault__12StateMachine(StateMachine *machine);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaPlayAnim *self, const struct AnimData *anim, int restart, int loop, float time);

ArenaPlayAnim *GetDesiredState__13ArenaPlayAnim(ArenaPlayAnim *self)
{
    PlayAnimData *data = self->machine->data;

    if ((self->config->timed && self->config->duration <= data->time) || data->done) {
        ArenaPlayAnim *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self && !self->config->timed) {
            self->vtable[9].call((char *)self + self->vtable[9].offset);
            self->vtable[4].call((char *)self + self->vtable[4].offset);
            if (self->config->hasRepeatAnim)
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->repeatAnim, 0, 1, 0.0f);
            else
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.0f);
        }
        return next;
    }
    return self;
}
