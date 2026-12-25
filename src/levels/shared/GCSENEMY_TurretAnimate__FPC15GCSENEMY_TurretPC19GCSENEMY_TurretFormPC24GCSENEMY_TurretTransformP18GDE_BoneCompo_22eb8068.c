/* GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor -- 840 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the base bone of an aiming turret about its yaw axis and its barrel bone
 * about the pitch axis, through the animation compositor when there is one and
 * directly in the bone components otherwise. Each rotation is first set to the
 * identity and then overwritten, as in the retail code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct ApeGeomInstance ApeGeomInstance;
typedef struct ApeAnimCompositor ApeAnimCompositor;
typedef struct APEGDE_BoneComponent APEGDE_BoneComponent;

typedef struct GDE_BoneComponents {
    QUAT rotation;                          /* 0x00 */
    char pad_10[0x20];
} GDE_BoneComponents;

typedef struct SpringState {
    float value;                            /* 0x00 */
    float velocity;                         /* 0x04 */
    float target;                           /* 0x08 */
} SpringState;

typedef struct GCSENEMY_Turret {
    SpringState yaw;                        /* 0x00 */
    SpringState pitch;                      /* 0x0C */
} GCSENEMY_Turret;

typedef struct GCSENEMY_TurretForm {
    int kind;                               /* 0x00 */
    unsigned int yawBone;                   /* 0x04 */
    unsigned int barrelBone;                /* 0x08 */
    char pad_0C[0x78];
    float yawOffset;                        /* 0x84 */
    char pad_88[0x10];
    float pitchOffset;                      /* 0x98 */
} GCSENEMY_TurretForm;

typedef struct GCSENEMY_TurretTransform {
    char pad_000[0x180];
    MATRIX43 yaw;                           /* 0x180 */
    MATRIX43 yawInverse;                    /* 0x1B0 */
    MATRIX43 pitch;                         /* 0x1E0 */
} GCSENEMY_TurretTransform;

extern float cosf(float x);
extern float sqrtf(float x);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FP15ApeGeomInstanceP17ApeAnimCompositorUi(
    ApeGeomInstance *geometry, ApeAnimCompositor *compositor, unsigned int bone);
extern void SetRot__20APEGDE_BoneComponentR4QUAT(APEGDE_BoneComponent *self, const QUAT *rotation);
extern void Quat_Multiply__FP4QUATPC4QUATT1(QUAT *out, const QUAT *a, const QUAT *b);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f) {
        angle -= 6.28318548f;
    } else if (angle < -3.14159274f) {
        angle += 6.28318548f;
    }
    return angle;
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void SetAxisAngle(QUAT *q, const VEC3 *axis, float angle)
{
    float half = angle * 0.5f;
    float c = cosf(half);
    float s = sqrtf(1.0f - c * c);

    if (half < 0.0f) {
        s = -s;
    }
    q->x = axis->x * s;
    q->y = axis->y * s;
    q->z = axis->z * s;
    q->w = c;
}

static __inline__ void RotateBone(GDE_BoneComponents *bone, const QUAT *rotation)
{
    Quat_Multiply__FP4QUATPC4QUATT1(&bone->rotation, &bone->rotation, rotation);
}

void GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(
    const GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form,
    const GCSENEMY_TurretTransform *transform, GDE_BoneComponents *bones,
    ApeGeomInstance *geometry, ApeAnimCompositor *compositor)
{
    if (form->kind == 2) {
        QUAT yaw;
        QUAT pitch;
        float angle;

        SetIdentity(&yaw);
        SetAxisAngle(&yaw, &transform->yaw.row[2], WrapAngle(turret->yaw.value + form->yawOffset));
        if (geometry != 0 && compositor != 0) {
            SetRot__20APEGDE_BoneComponentR4QUAT(
                ANIM_GetBoneComponents__FP15ApeGeomInstanceP17ApeAnimCompositorUi(geometry, compositor, form->yawBone), &yaw);
        } else {
            RotateBone(&bones[form->yawBone], &yaw);
        }

        angle = WrapAngle(turret->pitch.value + form->pitchOffset);
        SetIdentity(&pitch);
        SetAxisAngle(&pitch, &transform->pitch.row[2], angle);
        if (geometry != 0 && compositor != 0) {
            SetRot__20APEGDE_BoneComponentR4QUAT(
                ANIM_GetBoneComponents__FP15ApeGeomInstanceP17ApeAnimCompositorUi(geometry, compositor, form->barrelBone), &pitch);
        } else {
            RotateBone(&bones[form->barrelBone], &pitch);
        }
    }
}
