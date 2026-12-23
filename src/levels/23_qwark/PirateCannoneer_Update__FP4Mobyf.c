/* PirateCannoneer_Update__FP4Mobyf -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the cannoneer to its idle animation after a shot, starts the firing
 * animation when it is requested, and removes a dying cannoneer once its
 * particles are gone.
 */

typedef struct PAR_Group {
    char pad_00[0x24];
    int count;                  /* 0x24 */
} PAR_Group;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    PAR_Group *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void PirateCannoneer_Update__FP4Mobyf(Moby *self, float dt)
{
    PAR_Group *group = self->state;

    if (self->mode == 0) {
        int anim = MOBY_GetMobyAnim__FPC4Moby(self);

        if (anim == 0) {
            if (self->flags & 0x200000) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, 0.0f);
                self->flags &= ~0x200000;
            }
        } else if (anim == 5) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        }
    } else if (self->mode == 1) {
        if (group->count <= 0) {
            PAR_DestroyGroup__FP9PAR_Group(group);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
