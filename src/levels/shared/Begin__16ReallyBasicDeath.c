/* Begin__16ReallyBasicDeath -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death animation and sets the moby flags that go with dying.
 */

typedef struct {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    unsigned int anim;          /* 0x00 */
} DeathConfig;

typedef struct {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    const DeathConfig *config;  /* 0x0C */
} ReallyBasicDeath;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__16ReallyBasicDeath(ReallyBasicDeath *self)
{
    Moby *moby = self->machine->moby;

    moby->flags |= 8;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    moby->flags |= 0x40000;
}
