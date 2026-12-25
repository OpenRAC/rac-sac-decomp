/* Begin__14ControllerWait -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends to the waiting animation and starts the enemy's chase.
 */

typedef struct Controller {
    char pad_00[0x10];
    struct Moby *moby; /* 0x10 */
} Controller;

typedef struct ControllerWait {
    char pad_00[0x4];
    Controller *controller; /* 0x04 */
    char pad_08[0x4];
    struct Moby *enemy; /* 0x0C */
    const unsigned char *attack; /* 0x10 */
    const unsigned int *anim; /* 0x14 */
} ControllerWait;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void EnemyController_StartChase__FP4MobyUi(struct Moby *moby, unsigned int attack);

void Begin__14ControllerWait(ControllerWait *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->controller->moby, *self->anim, 0.125f, 0, 1, 0.0f);
    EnemyController_StartChase__FP4MobyUi(self->enemy, *self->attack);
}
