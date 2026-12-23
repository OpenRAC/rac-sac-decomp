/* PostAnimCallback__9JackDeathP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Animation callback of Jack's death: once the animation passes its trigger
 * time, sets off a firecracker at the bone position and hides the moby, then
 * emits a wedge of sparks there every frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;               /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x38];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

typedef struct SPARK_WedgeEmitter {
    VEC3 forward;               /* 0x00 */
    VEC3 left;                  /* 0x0C */
    VEC3 up;                    /* 0x18 */
    VEC3 pos;                   /* 0x24 */
    float field_30;
    float field_34;
    float angleX;               /* 0x38 */
    float angleY;               /* 0x3C */
    float floorHeight;          /* 0x40 */
    float scale;                /* 0x44 */
    void *params;               /* 0x48 */
} SPARK_WedgeEmitter;

typedef struct JackDeathState {
    char pad_00[0x30];
    unsigned char exploded;     /* 0x30 */
} JackDeathState;

typedef struct JackDeathOwner {
    char pad_00[0x0C];
    JackDeathState *state;      /* 0x0C */
} JackDeathOwner;

typedef struct JackDeath {
    int field_00;
    JackDeathOwner *owner;      /* 0x04 */
} JackDeath;

extern float g_FudgeOffFloor;
extern char D_L11_002C5D08[];
extern int D_L11_00284EA8;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *emitter, int count, float a, float b);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__9JackDeathP4Moby(JackDeath *self, Moby *moby)
{
    JackDeathState *state = self->owner->state;

    if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 4.0333333f) {
        VEC3 pos;
        SPARK_WedgeEmitter emitter;

        if (!state->exploded) {
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 0x15, 1, 1);
            pos.y += g_FudgeOffFloor;
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &pos);
            state->exploded = 1;
            moby->drawFlags |= 2;
        }
        emitter.params = D_L11_002C5D08;
        Copy(&emitter.forward, &moby->forward);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&emitter.up, &emitter.left, &emitter.forward);
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &emitter.pos, 0x15, 1, 0);
        emitter.pos.y += g_FudgeOffFloor;
        emitter.angleY = emitter.angleX = 0.52359879f;
        emitter.field_30 = 0.05f;
        emitter.field_34 = 0.1f;
        emitter.scale = 1.0f;
        emitter.floorHeight = moby->pos.y;
        EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L11_00284EA8, &emitter, 5, 0.0f, 0.0f);
    }
}
