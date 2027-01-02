/* ArenaLizardThugHomingBeacon_PreDraw__FPC8MobyType -- 328 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps every active homing beacon on the shared target position and emits one
 * particle there on every fourth frame.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct BeaconState {
    char pad_00[0x14];
    unsigned int frames;                    /* 0x14 */
} BeaconState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    BeaconState *state;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
} MobyType;

typedef struct BeaconParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    void *params;                           /* 0x10 */
} BeaconParticle;

extern VEC3 D_L03_003DC780;
extern int D_L03_00294BC0;
extern char D_L03_00294BC8[];
extern BeaconParticle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void EmitParticle(int system, const VEC3 *pos, void *params)
{
    int count;
    BeaconParticle *particle = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        particle->life = 1.0f;
        particle->pos = *pos;
        particle->params = params;
    }
}

void ArenaLizardThugHomingBeacon_PreDraw__FPC8MobyType(const MobyType *type)
{
    Moby *moby;

    for (moby = type->mobys; moby != type->mobys + type->numMobys; moby++) {
        if (moby->flags & 1) {
            BeaconState *state = moby->state;

            if (moby->mode == 3) {
                CopyVec(&moby->pos, &D_L03_003DC780);
                state->frames++;
                if (state->frames >= 4) {
                    EmitParticle(D_L03_00294BC0, &moby->pos, D_L03_00294BC8);
                    state->frames = 0;
                }
            }
        }
    }
}
