/* BoltThiefBomb_Init__FP4Moby -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the bomb's content block: installs its vtable, sets up its
 * reticle, clears its timer and picks a random unit direction for its
 * velocity vector (a random height and a random angle around the vertical).
 * Returns 1.
 */
typedef struct Content {
    char pad_00[4];
    void *vt_04;                /* 0x04 */
    char pad_08[0x7C - 0x08];
    int w_7C;                   /* 0x7C */
    float v[3];                 /* 0x80 */
} Content;

typedef struct Obj {
    char pad_00[0x58];
    Content *content;           /* 0x58 */
} Obj;

extern char _vt$20BoltThiefBombContent[];
extern char g_reticleDefaultParams[];

extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(char *r, int type, unsigned int a, unsigned int b, const char *params);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

int BoltThiefBomb_Init__FP4Moby(Obj *self)
{
    Content *s;
    float *v;
    float theta;
    float c;
    float sn;
    float rho;

    s = self->content;
    if (s != 0) {
        s->vt_04 = _vt$20BoltThiefBombContent;
    }
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams((char *)s + 8, 3, 0x19, 0x1A, g_reticleDefaultParams);
    s->w_7C = 0;
    v = s->v;
    v[2] = (float) rand() * 9.3132257e-10f - 1.0f;
    theta = (float) rand() * 2.9258362e-09f - 3.14159274f;
    c = cosf(theta);
    sn = sqrtf(1.0f - c * c);
    if (theta < 0.0f) {
        sn = -sn;
    }
    rho = sqrtf(1.0f - v[2] * v[2]);
    v[0] = c * rho;
    v[1] = sn * rho;
    return 1;
}
