/* CanActivate__11BasicGetHit -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the hit reaction start again once the configured number of frames has
 * passed since the last one.
 */

struct State;
struct StateMachine;
typedef struct StateMachine StateMachine;

typedef struct BasicGetHitConfig {
    unsigned int anim;       /* 0x00 */
    float minInterval;       /* 0x04 */
    int knockback[1];        /* 0x08 */
} BasicGetHitConfig;

typedef struct BasicGetHit {
    int unk_00;
    StateMachine *machine;            /* 0x04 */
    const void *vtable;               /* 0x08 */
    const BasicGetHitConfig *config;  /* 0x0C */
    struct State *next;               /* 0x10 */
    unsigned int lastHitFrame;        /* 0x14 */
} BasicGetHit;

extern unsigned int g_frameCount;

int CanActivate__11BasicGetHit(BasicGetHit *self)
{
    return (float)(g_frameCount - self->lastHitFrame) > self->config->minInterval;
}
