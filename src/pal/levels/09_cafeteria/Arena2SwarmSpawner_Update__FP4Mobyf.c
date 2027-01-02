/* Arena2SwarmSpawner_Update__FP4Mobyf -- 876 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Releases swarms from the active tubes at a fixed interval and lets trash fall
 * out of each active tube in turn. When no challenge runs and the player leaves
 * the tubes active for too long, the help message about the spawners is shown.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

/* A placed piece of scenery; its matrix comes first. */
typedef struct Tie {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} Tie;

typedef struct SwarmSpawnerParams {
    Tie *tubes[4];                          /* 0x00 */
} SwarmSpawnerParams;

typedef struct SwarmSpawnerState {
    int field_00;                           /* 0x00 */
    float spawnInterval;                    /* 0x04 */
    unsigned int spawnLimit;                /* 0x08 */
    unsigned int spawnCount;                /* 0x0C */
    unsigned int trashTube;                 /* 0x10 */
    unsigned int lastActiveCount;           /* 0x14 */
    unsigned char active[4];                /* 0x18 */
} SwarmSpawnerState;

typedef struct Moby {
    char pad_00[0x54];
    SwarmSpawnerParams *params;             /* 0x54 */
    SwarmSpawnerState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

extern int D_L09_00292BF0;
extern const VEC3 D_L09_002D2218;
extern const VEC3 D_L09_002D2228;
extern const char D_L09_002CDC40[];
extern void Arena2SwarmSpawner_SpawnSwarmsFromActiveTubes__FP4Moby(Moby *self);
extern void Arena2Trash_Spawn__FP3TiePC4VEC3T1f(Tie *tube, const VEC3 *pos, const VEC3 *velocity, float scale);
extern int Arena_GetActiveChallenge__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ void CopyVec3(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

void Arena2SwarmSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    SwarmSpawnerState *state = self->state;
    SwarmSpawnerParams *params = self->params;
    unsigned int activeCount;
    unsigned int i;

    self->timer += dt;
    if (self->timer > state->spawnInterval) {
        state->trashTube = 0;
        state->spawnCount = 0;
        self->timer = 0.0f;
    }
    if (state->spawnCount < state->spawnLimit) {
        Arena2SwarmSpawner_SpawnSwarmsFromActiveTubes__FP4Moby(self);
        state->spawnCount++;
    }
    state->trashTube = (state->trashTube + 1) & 7;
    activeCount = 0;
    for (i = 0; i < 4; i++) {
        if (state->active[i]) {
            if (state->trashTube == i) {
                VEC3 pos;
                VEC3 velocity;

                CopyVec3(&pos, &params->tubes[i]->pos);
                AddScaled(&pos, &params->tubes[i]->up, D_L09_002D2218.x);
                AddScaled(&pos, &params->tubes[i]->forward, D_L09_002D2218.y);
                AddScaled(&pos, &params->tubes[i]->right, D_L09_002D2218.z);
                ScaleVec3(&velocity, &params->tubes[i]->up, D_L09_002D2228.x);
                AddScaled(&velocity, &params->tubes[i]->forward, D_L09_002D2228.y);
                AddScaled(&velocity, &params->tubes[i]->right, D_L09_002D2228.z);
                Arena2Trash_Spawn__FP3TiePC4VEC3T1f(params->tubes[i], &pos, &velocity, 1.0f);
            }
            activeCount++;
        }
    }
    if (Arena_GetActiveChallenge__Fv() == 0) {
        if (activeCount != 0 && activeCount >= state->lastActiveCount) {
            D_L09_00292BF0--;
            if (D_L09_00292BF0 == 0) {
                if (!HUDHELP_WasShown__Fi(-50)) {
                    SHOW_HELP(D_L09_002CDC40, -50);
                    D_L09_00292BF0 = 1500;
                } else if (D_L09_00292BF0 == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-50);
                    SHOW_HELP(D_L09_002CDC40, -50);
                    D_L09_00292BF0 = 1500;
                }
            }
        } else {
            D_L09_00292BF0 = 7500;
        }
        state->lastActiveCount = activeCount;
    }
}
