/* StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the hit reaction the active state and starts a knockback with the
 * given speeds and directions, keeping the launch animations when there are any.
 */

struct Moby;

struct Navigate;
struct VEC4;

typedef struct LaunchAnims {
    unsigned char anim[4];
} LaunchAnims;

typedef struct BasicGetHitData {
    char knockback[0x20];      /* 0x00 */
    struct Navigate *nav;      /* 0x20 */
    float unk_24;              /* 0x24 */
    LaunchAnims anims;         /* 0x28 */
    unsigned char inKnockback; /* 0x2C */
    unsigned char launchPhase; /* 0x2D */
} BasicGetHitData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicGetHitData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicGetHit {
    int unk_00;
    StateMachine *machine;   /* 0x04 */
} BasicGetHit;

extern const LaunchAnims G_kb_null_anims;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(void *knockback, struct Moby *moby, float speed, float lift, const struct VEC4 *direction, const struct VEC4 *normal, struct Moby *source, unsigned char *phase, LaunchAnims anims);

static __inline__ void StartLaunch(BasicGetHitData *data, struct Moby *moby, float speed, float lift, const struct VEC4 *direction, const struct VEC4 *normal, struct Moby *source, LaunchAnims anims)
{
    Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(data->knockback, moby, speed, lift, direction, normal, source, 0, anims);
}

void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(BasicGetHit *self, struct Navigate *nav, float unk_24, float speed, float lift, const struct VEC4 *direction, const struct VEC4 *normal, struct Moby *source, const LaunchAnims *anims)
{
    BasicGetHitData *data;

    SetActiveState__12StateMachineP5State(self->machine, self);
    data = self->machine->data;
    StartLaunch(data, self->machine->moby, speed, lift, direction, normal, source, G_kb_null_anims);
    data->nav = nav;
    data->inKnockback = 1;
    data->unk_24 = unk_24;
    if (anims != 0) {
        data->anims = *anims;
        data->launchPhase = 0;
    } else {
        data->launchPhase = 0xFF;
    }
}
