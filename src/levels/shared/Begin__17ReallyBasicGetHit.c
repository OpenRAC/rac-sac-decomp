/* Begin__17ReallyBasicGetHit -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hit reaction animation and records the frame it began on.
 */

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    unsigned int anim;          /* 0x00 */
} GetHitConfig;

typedef struct {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    const GetHitConfig *config; /* 0x0C */
    unsigned int startFrame;    /* 0x10 */
} ReallyBasicGetHit;

extern unsigned int g_frameCount;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__17ReallyBasicGetHit(ReallyBasicGetHit *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    self->startFrame = g_frameCount;
}
