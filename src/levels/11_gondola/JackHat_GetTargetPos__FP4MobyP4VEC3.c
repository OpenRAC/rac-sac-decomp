/* JackHat_GetTargetPos__FP4MobyP4VEC3 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point the hat flies to: its target, or else the predicted position of the
 * player, raised by the height of the hat.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Cubic { float a, b, c, d; } Cubic;
typedef struct Cubic3D { Cubic x, y, z; } Cubic3D;

/* What a thrown hat keeps. */
typedef struct JackHat {
    Cubic3D path;               /* 0x00 */
    VEC2 endStep;               /* 0x30 */
    char ribbon[0x1C];          /* 0x38 */
    struct Moby *target;        /* 0x54 */
    struct Moby *owner;         /* 0x58 */
    float height;               /* 0x5C */
    float field_60;             /* 0x60 */
    float speed;                /* 0x64 */
    float timeScale;            /* 0x68 */
    float field_6C;             /* 0x6C */
    int leadTime;               /* 0x70 */
    int sound;                  /* 0x74 */
    VEC3 axis;                  /* 0x78 */
    float rotation[4];          /* 0x84 */
    int life;                   /* 0x94 */
} JackHat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x04];
    struct MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    JackHat *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct Predictor { char pad_00[0x3C]; } Predictor;
typedef struct PredictorConstraints PredictorConstraints;

typedef struct PLAYER {
    char pad_000[0x240];
    float groundHeight;         /* 0x240 */
    char pad_244[0xB8];
    Predictor predictor;        /* 0x2FC */
    char pad_338[0x778];
    const PredictorConstraints *constraints;    /* 0xAB0 */
} PLAYER;

typedef struct ActivePlayer { PLAYER *player; } ActivePlayer;
extern ActivePlayer g_pActivePlayer;
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const Predictor *self, VEC2 *out, unsigned int frames, const PredictorConstraints *constraints);

static __inline__ void Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

void JackHat_GetTargetPos__FP4MobyP4VEC3(Moby *moby, VEC3 *out)
{
    JackHat *hat = moby->state;

    if (hat->target != 0) {
        Copy(out, &hat->target->pos);
    } else {
        VEC2 predicted;

        Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(&g_pActivePlayer.player->predictor, &predicted, hat->leadTime, g_pActivePlayer.player->constraints);
        out->x = predicted.x;
        out->z = predicted.y;
        out->y = g_pActivePlayer.player->groundHeight;
    }
    out->y += hat->height;
}
