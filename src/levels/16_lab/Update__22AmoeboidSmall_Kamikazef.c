/* Update__22AmoeboidSmall_Kamikazef -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chases the target, breaking objects on the way. Close to the target the small
 * amoeboid starts its last animation, and it explodes when that is done.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void AmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Update__10BasicChasef(State *self, float dt);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Update__22AmoeboidSmall_Kamikazef(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 5) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            AmoeboidSmall_Explode__FP4Moby(moby);
    } else if (DistanceSquaredXZ(&moby->pos, ENEMYTARGET_GetTargetPos__FUi(0)) < 0.64f) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
    } else {
        Update__10BasicChasef(self, dt);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.3f, 0.3f, 0);
    }
}
