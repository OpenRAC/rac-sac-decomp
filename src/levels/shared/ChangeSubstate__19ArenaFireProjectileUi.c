/* ChangeSubstate__19ArenaFireProjectileUi -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of the projectile attack: blends to its animation and restarts its
 * timer.
 */

typedef struct AnimData {
    int anim;
} AnimData;

typedef struct FireAnims {
    AnimData *aim;
    AnimData *fire;
    int pad8;
    AnimData *charge;
    AnimData *recover;
    int pad14[2];
    AnimData *start;
} FireAnims;

typedef struct FireData {
    float timer;
    unsigned char substate;
    unsigned int flags;
} FireData;

typedef struct BehaviorContext {
    char pad0[0xC];
    FireData *data;
} BehaviorContext;

typedef struct ArenaFireProjectile {
    void *vtable;
    BehaviorContext *context;
    int pad8[2];
    FireAnims *anims;
} ArenaFireProjectile;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaFireProjectile *self, const AnimData *anim, int restart, int loop, float time);

void ChangeSubstate__19ArenaFireProjectileUi(ArenaFireProjectile *self, unsigned int substate)
{
    FireData *data = self->context->data;

    if (data->substate == 3)
        data->flags |= 0x10;
    switch (substate) {
    case 0:
        if (self->anims->start->anim != -1)
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->start, 0, 1, 0.0f);
        break;
    case 1:
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->aim, 0, 1, 0.0f);
        break;
    case 2:
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->charge, 0, 1, 0.0f);
        data->timer = 0.0f;
        break;
    case 3:
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->fire, 0, 1, 0.0f);
        data->timer = 0.0f;
        data->flags |= 4;
        break;
    case 4:
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->recover, 0, 1, 0.0f);
        break;
    }
    data->substate = substate;
}
