/* CuffLinkBomb_HitEnemy__FP4MobyT0 -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the bomb to the enemy it hit when that enemy supports an effect
 * callback: keeps its transform relative to the enemy and starts the attached
 * animation. Otherwise the bomb explodes on the spot.
 */

typedef struct Moby Moby;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct EffectCallback EffectCallback;
typedef struct EffectCallbackManager EffectCallbackManager;
typedef struct Content Content;

typedef struct CuffLinkBombConfig CuffLinkBombConfig;

typedef struct ContentVtable {
    char pad_00[0x18];
    short getConfigDelta;       /* 0x18 */
    short getConfigIndex;       /* 0x1A */
    CuffLinkBombConfig *(*getConfig)(void *self); /* 0x1C */
} ContentVtable;

struct Content {
    int unk_00;
    ContentVtable *vtable;      /* 0x04 */
};

typedef struct MobyForm {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
    char pad_40[0x20];
    EffectCallbackManager *(*getEffectManager)(Moby *moby); /* 0x60 */
} MobyForm;

typedef struct MobyType {
    char pad_00[0x10];
    MobyForm *form;             /* 0x10 */
} MobyType;

typedef struct CuffLinkBombState {
    char effect[0x28];          /* 0x00, starts with the EffectCallback */
    VEC3 hitPos;                /* 0x28 */
    Moby *enemy;                /* 0x34 */
    float scale;                /* 0x38 */
    char pad_3C[0x2C];
    QUAT rotation;              /* 0x68 */
    float rotationSpeed;        /* 0x78 */
    char pad_7C[0x04];
    CuffLinkBombConfig *config; /* 0x80 */
    char pad_84[0x8C];
    VEC3 offset;                /* 0x110 */
    char pad_11C[0x0C];
    float enemyScale;           /* 0x128 */
    VEC3 right;                 /* 0x12C */
    VEC3 up;                    /* 0x138 */
    VEC3 forward;               /* 0x144 */
} CuffLinkBombState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    char pad_44;
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    void *state;                /* 0x58 */
    char pad_5C[0x08];
    int flags;                  /* 0x64 */
    char pad_68[0x08];
    float timer;                /* 0x70 */
};

extern float sqrtf(float x);
extern void Add__21EffectCallbackManagerP14EffectCallback(EffectCallbackManager *self, EffectCallback *callback);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const MATRIX4 *in, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4PC8MATRIX43(MATRIX43 *out, const MATRIX4 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern void Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(QUAT *out, const MATRIX43 *in);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int unk_1, int unk_2, float start);
extern void CuffLinkBomb_Explode__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleMatrix(MATRIX43 *m, float s)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, m, s, s, s);
}

void CuffLinkBomb_HitEnemy__FP4MobyT0(Moby *moby, Moby *enemy)
{
    CuffLinkBombState *state = moby->state;
    Content *content = 0;

    if (enemy->type->form->flags & 0x4000) {
        content = enemy->state;
    }
    if (content != 0) {
        CuffLinkBombConfig *config = content->vtable->getConfig((char *)content + content->vtable->getConfigDelta);

        if (config != 0 && enemy->type->form->getEffectManager != 0) {
            EffectCallbackManager *manager = enemy->type->form->getEffectManager(enemy);

            if (manager != 0) {
                MATRIX43 inverse;
                MATRIX43 local;

                moby->mode = 2;
                state->enemy = enemy;
                state->config = config;
                Add__21EffectCallbackManagerP14EffectCallback(manager, (EffectCallback *)state->effect);
                VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&inverse, &state->enemy->matrix, 0);
                state->enemyScale = Length(&inverse.row[2]);
                MatrixMul__FP8MATRIX43PC7MATRIX4PC8MATRIX43(&local, &moby->matrix, &inverse);
                Copy(&state->offset, &local.row[3]);
                ScaleMatrix(&local, 1.0f / (state->enemyScale * state->scale));
                Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(&state->rotation, &local);
                Copy(&state->right, &local.row[0]);
                Copy(&state->up, &local.row[1]);
                Copy(&state->forward, &local.row[2]);
                moby->flags &= ~0x800;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
                moby->timer = 0.0f;
                state->rotationSpeed = 0.0f;
                return;
            }
        }
    }
    CuffLinkBomb_Explode__FP4MobyPC4VEC3(moby, &state->hitPos);
}
