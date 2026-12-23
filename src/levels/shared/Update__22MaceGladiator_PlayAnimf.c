/* Update__22MaceGladiator_PlayAnimf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds the gladiator until its random delay runs out, then starts the
 * animation; afterwards the common animation state takes over.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;    /* 0x46 */
    char pad_47[0x29];
    float delay;            /* 0x70 */
} Moby;

typedef struct SlowMotion {
    int unk_00;             /* 0x00 */
    float scale;            /* 0x04 */
} SlowMotion;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
    SlowMotion slowMotion;  /* 0x14 */
} ArenaStateMachine;

typedef struct ArenaPlayAnim {
    int unk_00;                 /* 0x00 */
    ArenaStateMachine *machine; /* 0x04 */
} ArenaPlayAnim;

extern void Begin__13ArenaPlayAnim(ArenaPlayAnim *self);
extern void Update__13ArenaPlayAnimf(ArenaPlayAnim *self, float dt);

static __inline__ float ScaleTime(const SlowMotion *slowMotion, float dt)
{
    if (slowMotion != 0)
        dt *= slowMotion->scale;
    return dt;
}

void Update__22MaceGladiator_PlayAnimf(ArenaPlayAnim *self, float dt)
{
    Moby *moby = self->machine->moby;
    SlowMotion *slowMotion = &self->machine->slowMotion;

    if (moby->phase == 7) {
        moby->delay -= ScaleTime(slowMotion, dt);
        if (moby->delay <= 0.0f) {
            Begin__13ArenaPlayAnim(self);
            moby->phase = 8;
        }
    } else {
        Update__13ArenaPlayAnimf(self, dt);
    }
}
