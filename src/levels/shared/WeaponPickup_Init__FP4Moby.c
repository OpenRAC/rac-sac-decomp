/* WeaponPickup_Init__FP4Moby -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a weapon pickup: resets its two attention getters, looks up which
 * weapon its model belongs to, chooses the starting mode, and keeps an
 * orthonormal copy of its matrix moved in front of the moby and onto the floor.
 * The result of the floor clamp is not used. As in the retail code, the weapon
 * index is checked against 20 although the table is searched for 19 entries.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct AttentionGetter {
    char pad_00[0x1C];
} AttentionGetter;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int model;        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;           /* 0x04 */
} MobyType;

typedef struct WeaponPickupParams {
    char pad_00[0x18];
    void *trigger;             /* 0x18 */
    unsigned char replayOnly;  /* 0x1C */
} WeaponPickupParams;

typedef struct WeaponPickupState {
    MATRIX4 matrix;            /* 0x00 */
    AttentionGetter getters[2]; /* 0x40 */
    int unk_78;                /* 0x78 */
    int unk_7C;                /* 0x7C */
    char pad_80[4];
    unsigned char weapon;      /* 0x84 */
    char pad_85[3];
    void *deliveryBot;         /* 0x88 */
} WeaponPickupState;

typedef struct Moby {
    MATRIX4 matrix;            /* 0x00 */
    MobyType *type;            /* 0x40 */
    unsigned char form;        /* 0x44 */
    unsigned char mode;        /* 0x45 */
    unsigned char phase;       /* 0x46 */
    char pad_47[0x0D];
    WeaponPickupParams *params; /* 0x54 */
    WeaponPickupState *state;  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;        /* 0x64 */
} Moby;

typedef struct PickupWeapon {
    unsigned int gadget;       /* 0x00 */
    char pad_04[8];
    unsigned int model;        /* 0x0C */
    char pad_10[0x0C];
} PickupWeapon;

extern const PickupWeapon D_L01_002AE628[19];
extern VEC4 D_L01_002AE848;
extern float D_L01_002AE858[2];
extern float D_L01_002AE860[2];
extern float D_L01_002AE868[2];
extern float D_L01_002AE870[2];

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void AttentionGetter_Reset__FP15AttentionGetterffff(AttentionGetter *self, float a, float b, float c, float d);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

int WeaponPickup_Init__FP4Moby(Moby *moby)
{
    WeaponPickupParams *params = moby->params;
    WeaponPickupState *state = moby->state;
    unsigned int model;
    unsigned int i;
    int n;

    if (params->replayOnly && !GLOBALVARS_IsInReplayMode__Fv()) {
        return -1;
    }
    for (n = 0; n < 2; n++) {
        AttentionGetter_Reset__FP15AttentionGetterffff(&state->getters[n], D_L01_002AE858[n], D_L01_002AE860[n], D_L01_002AE868[n], D_L01_002AE870[n]);
    }
    model = moby->type->forms[moby->form].model;
    state->weapon = 0xFF;
    for (i = 0; i < 19; i++) {
        if (D_L01_002AE628[i].model == model) {
            state->weapon = i;
            break;
        }
    }
    if (state->weapon >= 20) {
        return 0;
    }
    state->unk_78 = 0;
    state->unk_7C = 0;
    moby->phase = 0;
    if (params->trigger != 0) {
        moby->mode = 0;
        moby->flags |= 0x20;
    } else {
        moby->mode = 2;
    }
    CopyMatrix(&state->matrix, &moby->matrix);
    Normalize(&state->matrix.row[0]);
    Normalize(&state->matrix.row[1]);
    Normalize(&state->matrix.row[2]);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->matrix.row[3], &moby->matrix, &D_L01_002AE848);
    GU_ClampToFloor__FP4VEC3fPfb(&state->matrix.row[3], 1.0f, 0, 1);
    state->deliveryBot = 0;
    return 1;
}
