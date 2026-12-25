/* UpdateExternalData__24ApeAnimChannelQuaternion -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Normalizes the animated rotation and turns it into the matrix that the channel drives, when it has changed.
 * The translation of the matrix stays as it is.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AMtx { u128 row[4]; } AMtx;

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

typedef struct AQuat { float x, y, z, w; } AQuat;

static __inline__ void Copy(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Scale(AQuat *out, const AQuat *q, float s)
{
    AQuat product;

    product.x = q->x * s;
    product.y = q->y * s;
    product.z = q->z * s;
    product.w = q->w * s;
    Copy(out, &product);
}

static __inline__ float InvLength(float x, float y, float z, float w)
{
    return EeRsqrt(1.0f, x * x + y * y + z * z + w * w);
}

static __inline__ void ScaleBy(AQuat *q, float s)
{
    AQuat unit;

    Scale(&unit, q, s);
    Copy(q, &unit);
}

/* Scales a rotation to unit length; its length comes from the four given components. */
static __inline__ void Normalize(AQuat *q, float x, float y, float z, float w)
{
    ScaleBy(q, InvLength(x, y, z, w));
}

typedef struct ApeAnimChannelQuaternion {
    char pad_00[4];
    struct AMtx *target;            /* 0x04 */
    char pad_08[4];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x1B];
    unsigned int semantic;          /* 0x28 */
    char pad_2C[4];
    AQuat value;                    /* 0x30 */
    AQuat rest;                     /* 0x40 */
} ApeAnimChannelQuaternion;

extern const u128 _10AVec3Const$ZERO;
extern AMtx *__4AMtxRC5AQuatRC5AVec3(AMtx *self, const AQuat *rotation, const u128 *translation);

static __inline__ void SetRotation(AMtx *mtx, const AQuat *rotation)
{
    AMtx built;

    __4AMtxRC5AQuatRC5AVec3(&built, rotation, &_10AVec3Const$ZERO);
    mtx->row[0] = built.row[0];
    mtx->row[1] = built.row[1];
    mtx->row[2] = built.row[2];
}

void UpdateExternalData__24ApeAnimChannelQuaternion(ApeAnimChannelQuaternion *self)
{
    if (self->dirty) {
        if (self->semantic == 0x13DB7 && self->target != 0) {
            Normalize(&self->value, self->value.x, self->value.y, self->value.z, self->value.w);
            SetRotation(self->target, &self->value);
        }
        self->dirty = 0;
    }
}
