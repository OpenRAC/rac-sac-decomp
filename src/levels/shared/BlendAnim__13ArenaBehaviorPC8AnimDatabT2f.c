/* BlendAnim__13ArenaBehaviorPC8AnimDatabT2f -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the object over to the given animation, unless there is none, and sets the
 * speed at which it plays.
 *
 * The retail code tests the address of the playback settings, which is never zero,
 * and has a branch for the case that it is; both are kept.
 */

typedef struct AnimPlayback {
    char unk_00;
    unsigned char looping;          /* 0x01 */
    char pad_02[2];
    float speed;                    /* 0x04 */
    char pad_08[4];
    float scale;                    /* 0x0C */
} AnimPlayback;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;                /* 0x48 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    AnimPlayback playback;          /* 0x14 */
} ArenaStateMachine;

typedef struct ArenaBehavior {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
} ArenaBehavior;

typedef struct AnimData {
    int anim;                       /* 0x00 */
    float speed;                    /* 0x04 */
    float blend;                    /* 0x08 */
} AnimData;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaBehavior *self, const AnimData *data, int loop, int restart, float start)
{
    ArenaStateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    AnimPlayback *playback = &machine->playback;

    if (data->anim != -1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, data->anim, data->blend, loop, restart, start);
        if (playback != 0) {
            playback->scale = data->speed;
            moby->anim->speed = playback->speed * playback->scale;
        } else {
            moby->anim->speed = 1.0f;
        }
    }
}
