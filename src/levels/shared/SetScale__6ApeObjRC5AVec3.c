/* SetScale__6ApeObjRC5AVec3 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the scale of the object, records whether it differs from one on any
 * axis and marks the object dirty.
 */

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                    /* 0x90 */
    struct AMtx *animMtx;           /* 0xA0 */
    unsigned long long unk_A4_0 : 1;
    unsigned long long unk_A4_1 : 1;
    unsigned long long scaled : 1;
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = __builtin_fabsf(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->x, b->x, tolerance).value && IsNear(a->y, b->y, tolerance).value &&
                   IsNear(a->z, b->z, tolerance).value;
    return result;
}

void SetScale__6ApeObjRC5AVec3(ApeObj *self, const AVec3 *scale)
{
    self->scale = *scale;
    self->scaled = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}
