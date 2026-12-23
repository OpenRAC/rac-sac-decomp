/* CLANKSTEALTH_SegmentController_Update__FP4Mobyf -- 812 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the stealth segments: when the player enters one, collects its enemies;
 * when he leaves it, awards the experience of those killed and raises the
 * stealth multiplier.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC3 min, max; } AABB;
typedef struct Trigger Trigger;

#define MAX_SEGMENTS 16
#define MAX_ENEMIES 24

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;           /* 0x30 */
    char pad_40[0x14];
    void *params;       /* 0x54 */
    void *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct SegmentParams {
    int xp[MAX_SEGMENTS];              /* 0x00 */
    Trigger *triggers[MAX_SEGMENTS];   /* 0x40 */
    Trigger *endTriggers[MAX_SEGMENTS]; /* 0x80 */
} SegmentParams;

typedef struct SegmentState {
    Moby *enemies[MAX_ENEMIES];       /* 0x00 */
    unsigned int numEnemies;          /* 0x60 */
    int segment;                      /* 0x64 */
    unsigned char done[MAX_SEGMENTS]; /* 0x68 */
} SegmentState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;          /* 0x030 */
    char pad_040[0x220];
    Moby *moby;        /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float D_L01_0026B5E4;         /* experience multiplier */
extern unsigned char D_L01_0026B5E8;
extern unsigned char D_L01_0026B5E9;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const Trigger *trigger, VEC3 *min, VEC3 *max);
extern void TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(const Trigger *trigger, VEC4 *center);
extern int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(Moby **found, int max, const void *center, const VEC3 *size, int a, int b, int c);
extern int MOBY_GetExpValue__FPC4Moby(const Moby *moby);
extern int MOBY_GetDeathCount__FPC4MobyPUi(const Moby *moby, unsigned int *id);
extern void MOBY_IncrementDeathCount__FUii(unsigned int id, int count);
extern void CLANKSTEALTH_GiveXP__FUi(unsigned int xp);
extern int CLANKSTEALTH_TextIdForMultipler__Fv(void);
extern void CLANKSTEALTH_DisplayText__FP4Mobyi(Moby *moby, int text);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void SetId(unsigned int *id, int value)
{
    *id = value;
}

void CLANKSTEALTH_SegmentController_Update__FP4Mobyf(Moby *self, float dt)
{
    SegmentState *state = self->state;
    SegmentParams *params = self->params;

    if (state->segment < 0) {
        unsigned int i;

        for (i = 0; i < MAX_SEGMENTS; i++) {
            if (params->triggers[i] != 0
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggers[i], &g_pActivePlayer->pos)
                && !state->done[i]) {
                unsigned int j = 0;
                AABB box;
                VEC3 size;
                VEC4 center;

                state->segment = i;
                D_L01_0026B5E8 = 0;
                TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(params->triggers[i], &box.min, &box.max);
                size.x = box.max.x - box.min.x;
                size.y = box.max.y - box.min.y;
                size.z = box.max.z - box.min.z;
                TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(params->triggers[i], &center);
                state->numEnemies = MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(state->enemies, MAX_ENEMIES, &center, &size, 0x29, 1, 2);
                while (j < state->numEnemies) {
                    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggers[i], &state->enemies[j]->pos))
                        j++;
                    else
                        state->enemies[j] = state->enemies[--state->numEnemies];
                }
            }
        }
    } else {
        if (D_L01_0026B5E8) {
            state->done[state->segment] = 1;
            state->segment = -1;
        }
        if (params->triggers[state->segment] != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->endTriggers[state->segment], &g_pActivePlayer->pos)) {
            unsigned int i;
            int xp = 0;

            D_L01_0026B5E9 = 0;
            for (i = 0; i < state->numEnemies; i++) {
                if (state->enemies[i]->flags & 1) {
                    xp += MOBY_GetExpValue__FPC4Moby(state->enemies[i]);
                    {
                        unsigned int id;
                        unsigned char count;

                        SetId(&id, 0x100);
                        count = MOBY_GetDeathCount__FPC4MobyPUi(state->enemies[i], &id);

                        MOBY_IncrementDeathCount__FUii(id, count);
                    }
                }
            }
            xp *= D_L01_0026B5E4;
            CLANKSTEALTH_GiveXP__FUi(xp + params->xp[state->segment]);
            {
                float next = D_L01_0026B5E4 + 0.03f;
                float limit = 1.3f;

                D_L01_0026B5E4 = *Min(&next, &limit);
            }
            D_L01_0026B5E9 = 1;
            CLANKSTEALTH_DisplayText__FP4Mobyi(g_pActivePlayer->moby, CLANKSTEALTH_TextIdForMultipler__Fv());
            state->done[state->segment] = 1;
            state->segment = -1;
        }
    }
}
