/* Update__23HenchbotGondola_Explodef -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down to the explosion of a henchbot, plays its last animation, then blows it up
 * and destroys it.
 */

typedef struct Moby Moby;

typedef struct ExplodeData {
    unsigned int substate;          /* 0x00 */
    float timer;                    /* 0x04 */
} ExplodeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ExplodeData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_Explode {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_Explode;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart,
                                               int loop, float time);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(Moby *moby, int boom);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Update__23HenchbotGondola_Explodef(HenchbotGondola_Explode *self, float dt)
{
    ExplodeData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    switch (data->substate) {
    case 0:
        data->timer += 1.0f;
        if (data->timer >= 50.0f) {
            data->substate = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 25, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(moby, 1);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        break;
    }
}
