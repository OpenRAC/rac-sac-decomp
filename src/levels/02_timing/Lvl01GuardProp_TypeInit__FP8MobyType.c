/* Lvl01GuardProp_TypeInit__FP8MobyType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the guard's spotlight and shared resources, and works out the
 * tangent, cosine and sine of the fifteen degree angle in the spotlight's parameters.
 */

typedef struct MobyType MobyType;

typedef struct SpotlightParams {
    float tangent;                  /* 0x00 */
    float cosine;                   /* 0x04 */
    float sine;                     /* 0x08 */
} SpotlightParams;

extern SpotlightParams D_L02_00212098;

extern float cosf(float x);
extern float sqrtf(float x);
extern void Spotlight_Init__Fv(void);
extern void NightWatchmanShared_TypeInit__Fv(void);

static __inline__ void SetSpotlightAngle(SpotlightParams *params, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    params->cosine = c;
    params->sine = s;
    params->tangent = s / c;
}

void Lvl01GuardProp_TypeInit__FP8MobyType(MobyType *type)
{
    Spotlight_Init__Fv();
    NightWatchmanShared_TypeInit__Fv();
    SetSpotlightAngle(&D_L02_00212098, 0.261799395f);
}
