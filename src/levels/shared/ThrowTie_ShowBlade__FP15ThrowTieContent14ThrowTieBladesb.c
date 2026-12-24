/* ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a blade of the tie at full size or shrinks it until it can no longer be seen.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ANIM_Manipulator {
    unsigned char enabled;          /* 0x00 */
    char pad_01[0x13];
    VEC4 rotation;                  /* 0x14 */
    VEC3 scale;                     /* 0x24 */
    unsigned int flags;             /* 0x30 */
} ANIM_Manipulator;

typedef struct ThrowTieContent {
    char pad_000[0x3C];
    ANIM_Manipulator bladeJoints[3]; /* 0x03C */
} ThrowTieContent;

static __inline__ void SetAll(VEC3 *v, float value)
{
    v->x = v->y = v->z = value;
}

void ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(ThrowTieContent *self, int blade,
                                                              int show)
{
    ANIM_Manipulator *joint = &self->bladeJoints[blade];
    VEC3 *scale = &joint->scale;

    joint->enabled = 1;
    joint->flags |= 4;
    if (show) {
        SetAll(scale, 1.0f);
    } else {
        SetAll(scale, 0.001f);
    }
}
