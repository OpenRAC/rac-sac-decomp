/* Arena4Drain_DrownMobys__FP4Moby -- 404 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pulls every caught enemy to the middle of the drain, then lets it sink and
 * destroys it once it is far enough down, counting it as an environment kill.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Tie;

typedef struct DrainParams {
    Tie *covers[4];             /* 0x00 */
    Moby *unk_10;               /* 0x10 */
} DrainParams;

typedef struct DrainState {
    float opening;              /* 0x00 */
    VEC3 home;                  /* 0x04 */
    Moby *caught[12];           /* 0x10 */
    unsigned int caughtCount;   /* 0x40 */
    unsigned int killCount;     /* 0x44 */
} DrainState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    DrainParams *params;        /* 0x54 */
    DrainState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);
extern void Arena4_AddEnviromentKill__Fv(void);

#define LERP_VEC(out, a, b, t) \
    { \
        VEC3 *result = (out); \
        result->x = ((b).x - (a).x) * (t) + (a).x; \
        result->y = ((b).y - (a).y) * (t) + (a).y; \
        result->z = ((b).z - (a).z) * (t) + (a).z; \
    }

void Arena4Drain_DrownMobys__FP4Moby(Moby *self)
{
    DrainState *state = self->state;
    unsigned int i;

    for (i = 0; i < state->caughtCount; i++) {
        Moby *moby = state->caught[i];
        float t = 1.0f - moby->timer * 0.25f;

        if (t <= 1.0f) {
            LERP_VEC(&moby->pos, moby->pos, self->pos, t)
            moby->timer -= 1.0f;
        } else {
            moby->pos.y += -15.0f * (1.0f / 25.0f);
            if (moby->pos.y < -10.0f) {
                Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv();
                Arena4_AddEnviromentKill__Fv();
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                state->caught[i] = state->caught[--state->caughtCount];
                state->killCount++;
            }
        }
    }
}
