/* OperaPowerup_InitType__FP8MobyType -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the type of the powerup, prepares the sine and cosine of the angles by which
 * its bobbing and its turning advance each frame, and registers its flares. Both
 * angles are the same, so the same sine and cosine are computed twice.
 */

struct MobyType;

extern struct MobyType *D_L18_0021446C;
extern float D_L18_0021445C;
extern float D_L18_00214460;
extern float D_L18_00214464;
extern float D_L18_00214468;
extern char g_AttentionGetter_flareConfig[];

extern float cosf(float x);
extern float sqrtf(float x);
extern void AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(void *config);

/* The sine and cosine of an angle of [-pi, pi]. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

void OperaPowerup_InitType__FP8MobyType(struct MobyType *type)
{
    D_L18_0021446C = type;
    SinCos(0.2f, &D_L18_0021445C, &D_L18_00214460);
    SinCos(0.2f, &D_L18_00214464, &D_L18_00214468);
    AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(g_AttentionGetter_flareConfig);
}
