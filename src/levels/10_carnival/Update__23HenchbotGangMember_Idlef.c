/* Update__23HenchbotGangMember_Idlef -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts one of the two idle animations at random when the current one ends,
 * and plays it at twice its speed.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;         /* 0x48 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;             /* 0x0C */
    struct Moby *moby;      /* 0x10 */
} StateMachine;

typedef struct HenchbotGangMember_Idle {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} HenchbotGangMember_Idle;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void Update__23HenchbotGangMember_Idlef(HenchbotGangMember_Idle *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, RandomInt(2) ? 2 : 3, 0.125f, 0, 1, 0.0f);
        moby->anim->speed *= 2.0f;
    }
}
