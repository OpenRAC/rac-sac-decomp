/* OperaDamQwark_InitType__FP8MobyType -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the spotlight and the cosine, sine and tangent of its 16 degree cone.
 */

struct MobyType;

typedef struct SpotlightCone {
    float tanAngle;                           /* 0x00 */
    float cosAngle;                           /* 0x04 */
    float sinAngle;                           /* 0x08 */
} SpotlightCone;

extern SpotlightCone D_L18_00214218;
extern void Spotlight_Init__Fv(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void SetConeAngle(SpotlightCone *cone, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    cone->cosAngle = c;
    cone->sinAngle = s;
    cone->tanAngle = s / c;
}

void OperaDamQwark_InitType__FP8MobyType(struct MobyType *type)
{
    Spotlight_Init__Fv();
    SetConeAngle(&D_L18_00214218, 16.0f * (3.14159265f / 180.0f));
}
