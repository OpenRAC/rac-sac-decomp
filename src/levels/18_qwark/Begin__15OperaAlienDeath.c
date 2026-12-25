/* Begin__15OperaAlienDeath -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death animation and the goo splash, sets flag 8 of the moby,
 * drops a powerup unless the wave is 0xFF and takes the enemy's node out of its
 * linked list.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GooSplashConfig GooSplashConfig;

typedef struct OperaAlienDeathConfig {
    unsigned int anim;                  /* 0x00 */
    int splash[1];                      /* 0x04, goo splash config */
} OperaAlienDeathConfig;

typedef struct ListNode {
    struct ListNode *next;              /* 0x00 */
    char pad_04[0x10];
    struct ListNode *previous;          /* 0x14 */
} ListNode;

typedef struct OperaAlienContent {
    char pad_00[0x08];
    ListNode node;                      /* 0x08 */
    char pad_20[0x10];
    int wave;                           /* 0x30 */
} OperaAlienContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    OperaAlienContent *state;           /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;                 /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct OperaAlienDeath {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x04];
    OperaAlienDeathConfig *config;      /* 0x0C */
} OperaAlienDeath;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void GooSplash_Spawn__FP4MobyPC15GooSplashConfig(Moby *moby, const GooSplashConfig *config);
extern void OperaPowerup_Spawn__FPC4VEC3(const VEC3 *pos);

static __inline__ void Unlink(ListNode *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

void Begin__15OperaAlienDeath(OperaAlienDeath *self)
{
    OperaAlienContent *content = self->machine->moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    GooSplash_Spawn__FP4MobyPC15GooSplashConfig(self->machine->moby, (const GooSplashConfig *)self->config->splash);
    self->machine->moby->flags |= 8;
    if (content->wave != 0xFF)
        OperaPowerup_Spawn__FPC4VEC3(&self->machine->moby->pos);
    Unlink(&content->node);
}
