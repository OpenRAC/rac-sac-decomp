/* BoltThiefBomb_Spawn__FP4MobyPC4VEC3T1ffUi -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a bomb thrown by the bolt thief and sets it on an arc along the given
 * direction, as far as the target within the two distance limits.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct BoltThiefBombState {
    Moby *owner;                /* 0x00 */
    char pad_04[0x30 - 0x04];
    int parabola;               /* 0x30 */
} BoltThiefBombState;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int form);
extern float ENEMYTARGET_GetTargetDist__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern int MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(void *config, const VEC3 *start, const VEC3 *end, float speed, float gravity);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

Moby *BoltThiefBomb_Spawn__FP4MobyPC4VEC3T1ffUi(Moby *owner, const VEC3 *start, const VEC3 *dir, float minDist, float maxDist, unsigned int id)
{
    Moby *bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xE75263F8, id, owner->matrix, 0);

    if (bomb != 0) {
        BoltThiefBombState *state = bomb->state;
        float dist;
        VEC3 end;

        state->owner = owner;
        CopyVec3(&bomb->pos, start);
        dist = ENEMYTARGET_GetTargetDist__FUiPC4VEC3(0, &bomb->pos);
        if (dist < minDist) {
            dist = minDist;
        }
        if (dist > maxDist) {
            dist = maxDist;
        }
        ScaleAdd(&end, &owner->pos, dir, dist);
        MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(&state->parabola, start, &end, 12.0f, -9.8f);
    }
    return bomb;
}
