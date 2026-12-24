/* TreehousePlasmaBall_Init__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the ball's radius, creates its particle group and resolves its trigger.
 */

typedef struct {
    char pad_00[0x14];
    float radius;                   /* 0x14 */
} State;

typedef struct {
    int id;                         /* 0x00 */
} ParticleKind;

struct TriggerLink;

typedef struct {
    char pad_00[0x54];
    struct TriggerLink *params;     /* 0x54 */
    State *state;                   /* 0x58 */
} Moby;

extern ParticleKind D_L31_002496D8;
extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int kind, int mode);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

int TreehousePlasmaBall_Init__FP4Moby(Moby *moby)
{
    struct TriggerLink *params = moby->params;
    State *state = moby->state;

    state->radius = 0.2f;
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(state, D_L31_002496D8.id, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(params);
    return 1;
}
