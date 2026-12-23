/* Begin__19ExpatState_BackAway -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins the base back-away state, then sets the playback speed of the actor's
 * animation to the back-away speed shared by the expats.
 */

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct ActorMoby {
    char pad_00[0x48];
    AnimState *anim;                /* 0x48 */
} ActorMoby;

typedef struct Actor {
    char pad_00[0x10];
    ActorMoby *moby;                /* 0x10 */
} Actor;

typedef struct ExpatState_BackAway {
    int field_00;
    Actor *actor;                   /* 0x04 */
} ExpatState_BackAway;

extern float G_ExpatShared_BackAwayAnimSpeed;

extern void Begin__8BackAway(void *self);

void Begin__19ExpatState_BackAway(ExpatState_BackAway *self)
{
    Begin__8BackAway(self);
    self->actor->moby->anim->speed = G_ExpatShared_BackAwayAnimSpeed;
}
