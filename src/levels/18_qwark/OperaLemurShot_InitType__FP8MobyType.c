/* OperaLemurShot_InitType__FP8MobyType -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the type of the lemur shot: fills the tables of twenty random points
 * within a range of distances, sines and cosines of random angles and
 * colours, and finds the impact sound.
 */

struct MobyType;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

extern struct MobyType *D_L18_0021426C;
extern VEC3 D_L18_0034D3A0[20];
extern float D_L18_0034D490[20];
extern float D_L18_0034D4E0[20];
extern unsigned int D_L18_0034D530[20];
typedef struct Range {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} Range;

extern const Range D_L18_0024CDD0;
extern SOUND_ASSET_HANDLE D_L18_0034AFB8;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

/* The sine and cosine of an angle of [-pi, pi]. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);

    *sine = SinFromCos(angle, c);
    *cosine = c;
}

static __inline__ void RandomDirection(VEC3 *v)
{
    float angle;
    float c;
    float s;
    float r;

    v->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    r = sqrtf(1.0f - v->z * v->z);
    v->x = c * r;
    v->y = s * r;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return lo + span * ((float)rand() * 4.656613e-10f);
}

static __inline__ void Scale(VEC3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

void OperaLemurShot_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int i;

    D_L18_0021426C = type;
    for (i = 0; i < 20; i++) {
        RandomDirection(&D_L18_0034D3A0[i]);
        Scale(&D_L18_0034D3A0[i], RandomRange(D_L18_0024CDD0.min, D_L18_0024CDD0.max));
        SinCos(RandomRange(-3.1415927f, 3.1415927f), &D_L18_0034D490[i], &D_L18_0034D4E0[i]);
        D_L18_0034D530[i] = MU_LerpColor__FUiUif(0x99003366, 0x99207A99, (float)rand() * 4.656613e-10f);
    }
    LoadSound(&D_L18_0034AFB8, 0x6DBE0EA3, 0xE4AF2ED1);
}
