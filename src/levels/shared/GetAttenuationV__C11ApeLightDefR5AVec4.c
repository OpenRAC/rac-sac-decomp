/* GetAttenuationV__C11ApeLightDefR5AVec4 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the three attenuation factors to x, y and z of the vector and the
 * intensity to w.
 */

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct ApeLightDef {
    char pad_00[0x90];
    float intensity;                /* 0x90 */
    float constantAtten;            /* 0x94 */
    float linearAtten;              /* 0x98 */
    float quadraticAtten;           /* 0x9C */
} ApeLightDef;

static __inline__ void SetVec4(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void GetAttenuationV__C11ApeLightDefR5AVec4(const ApeLightDef *self, AVec4 *out)
{
    SetVec4(out, self->constantAtten, self->linearAtten, self->quadraticAtten, self->intensity);
}
