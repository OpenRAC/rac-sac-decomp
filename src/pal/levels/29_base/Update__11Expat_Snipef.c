/* Update__11Expat_Snipef -- 420 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steps the sniping through its substates: waits for the first animation, fires three
 * shots while the aim point moves on, then sets the cooldown.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ExpatData {
    char pad_00[0x74];
    int fired;                      /* 0x74 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct AimData {
    VEC3 pos;                       /* 0x00 */
    VEC2 step;                      /* 0x0C */
} AimData;

typedef struct StateMachine {
    char pad_00[0xC];
    AimData *data;                  /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Expat_Snipe {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned int shots;             /* 0x0C */
    unsigned char field_10;         /* 0x10 */
    unsigned char cooldown;         /* 0x11 */
    unsigned int substate;          /* 0x14 */
} Expat_Snipe;

extern int rand(void);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void ChangeSubstate__11Expat_SnipeUi(Expat_Snipe *self, unsigned int substate);

static __inline__ int RandomBelow(int n)
{
    return rand() % n;
}

void Update__11Expat_Snipef(Expat_Snipe *self, float dt)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;

    self->cooldown = 0;
    switch (self->substate) {
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__11Expat_SnipeUi(self, 4);
        break;
    case 4:
        if (data->fired == 0 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 1.0f / 15.0f) {
            data->fired = 1;
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->shots++;
            if (self->shots < 3) {
                AimData *aim = self->machine->data;

                aim->pos.x += aim->step.x;
                aim->pos.z += aim->step.y;
                ChangeSubstate__11Expat_SnipeUi(self, 4);
            } else {
                ChangeSubstate__11Expat_SnipeUi(self, 5);
            }
        }
        break;
    case 5:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            int delay;
            float delayScale;

            data->fired = 0;
            delay = RandomBelow(7) + 18;
            delayScale = MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
            self->field_10 = 0;
            self->cooldown = delay * delayScale;
        }
        break;
    }
}
