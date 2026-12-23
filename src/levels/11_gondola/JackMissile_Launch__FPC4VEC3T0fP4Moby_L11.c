/* JackMissile_Launch__FPC4VEC3T0fP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a missile at a position, facing the given direction, with a flash in
 * front of it and a cone of smoke, and returns it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct MissileState {
    char pad_00[4];
    float speed;                    /* 0x04 */
    Moby *target;                   /* 0x08 */
} MissileState;

struct FLASH_EmitterConfig;

typedef struct FlashParticle {
    float life;                     /* 0x00 */
    VEC3 position;                  /* 0x04 */
    const struct FLASH_EmitterConfig *config;   /* 0x10 */
} FlashParticle;

typedef struct PAR_SystemIdOrGroup {
    int system;                     /* 0x00 */
    void *group;                    /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct SmokeConeEmitter {
    const Moby *moby;               /* 0x00 */
    float angle;                    /* 0x04 */
    const void *config;             /* 0x08 */
} SmokeConeEmitter;

extern int D_L11_00284E4C;
extern int D_L11_00284E98;
extern struct FLASH_EmitterConfig g_jm_flashCfg;
extern const char D_L11_002C5B10[];
extern const MATRIX4 g_identityMatrix;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix,
                                                int n);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y,
                                                              float z);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(PAR_SystemIdOrGroup *target,
    const SmokeConeEmitter *emitter, int count, float age, float step);

static __inline__ void ScaleMatrix(MATRIX4 *matrix, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, matrix, scale, scale, scale);
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* Emits one flash at a position. */
static __inline__ void EmitFlash(int system, const VEC3 *position, const struct FLASH_EmitterConfig *config)
{
    int count;
    FlashParticle *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        flash->life = 1.0f;
        flash->position = *position;
        flash->config = config;
    }
}

Moby *JackMissile_Launch__FPC4VEC3T0fP4Moby(const VEC3 *position, const VEC3 *direction, float speed,
                                            Moby *target)
{
    Moby *missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x33412473, 0x33412473, &g_identityMatrix, 0);
    MissileState *state;
    VEC3 front;
    SmokeConeEmitter emitter;
    PAR_SystemIdOrGroup smoke;

    if (missile == 0)
        return 0;
    state = missile->state;
    missile->flags |= 0x800;
    state->speed = speed;
    state->target = target;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&missile->matrix.row[0], (VEC3 *)&missile->matrix.row[1],
                                       direction);
    CopyVector((VEC3 *)&missile->matrix.row[2], direction);
    CopyVector((VEC3 *)&missile->matrix.row[3], position);
    missile->mode = 0;
    ScaleMatrix(&missile->matrix, 1.0f);
    front.x = position->x + direction->x * 0.6f;
    front.y = position->y + direction->y * 0.6f;
    front.z = position->z + direction->z * 0.6f;
    EmitFlash(D_L11_00284E4C, &front, &g_jm_flashCfg);
    emitter.angle = 0.52359879f;
    emitter.config = D_L11_002C5B10;
    emitter.moby = missile;
    smoke.system = D_L11_00284E98;
    smoke.group = 0;
    EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(&smoke, &emitter, 20, 0.0f, 0.05f);
    return missile;
}
