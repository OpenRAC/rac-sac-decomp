/* Update__15GBP_GoToScannerf -- 1248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves and turns the bot smoothly from where it started to its place in front
 * of the scanner while the walk animation plays, then starts the scanning
 * animation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC3 right;                 /* 0x00 */
    float pad_0C;
    VEC3 up;                    /* 0x10 */
    float pad_1C;
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct ScannerData {
    VEC3 startPos;              /* 0x00 */
    VEC3 startDir;              /* 0x0C */
    Moby *scanner;              /* 0x18 */
} ScannerData;

typedef struct StateMachine {
    char pad_00[0xC];
    ScannerData *data;          /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern float sqrtf(float x);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float EaseFloat(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static __inline__ void EaseVec3(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = EaseFloat(&a->x, &b->x, t);
    out->y = EaseFloat(&a->y, &b->y, t);
    out->z = EaseFloat(&a->z, &b->z, t);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(lengthSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void Update__15GBP_GoToScannerf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    ScannerData *data = self->machine->data;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 0x12) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x21, 0.125f, 0, 1, 0.0f);
        } else {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
            float duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 0x12);
            float t = time / duration;
            VEC3 endPos;
            VEC3 endDir;

            AddScaled(&endPos, &data->scanner->pos, &data->scanner->forward, 0.5f);
            EaseVec3(&moby->pos, &data->startPos, &endPos, t);
            Negate(&endDir, &data->scanner->forward);
            EaseVec3(&moby->forward, &data->startDir, &endDir, t);
            Normalize(&moby->forward);
            moby->right.x = moby->forward.z;
            moby->right.y = 0.0f;
            moby->right.z = -moby->forward.x;
            MOBY_Moved__FP4Moby(moby);
        }
    }
}
