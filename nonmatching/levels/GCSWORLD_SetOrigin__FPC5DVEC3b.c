/* GCSWORLD_SetOrigin__FPC5DVEC3b -- 260 bytes. LEVEL24.REL 0x0F8AB0 (2 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x7C; 2 of 65 words differ.
 * Everything matches except the argument loads of the first double-subtract
 * call, which are emitted in the opposite order: retail loads the reference
 * value first and the position value second, the attempt does the reverse.
 * Mismatch class: instruction scheduling of argument loads.
 *
 * Stores a new origin into the global world record: the double-precision
 * position, its single-precision copy, the float-space delta from the
 * reference origin, and a flag byte.
 *
 * Reopen with the first subtraction written through the same base-pointer
 * expression as the second and third (the attempt uses a different form for
 * x than for y and z), which may change the order the operands are
 * evaluated.
 */
typedef struct DVEC3 {
    double x;
    double y;
    double z;
} DVEC3;

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct GcsOrigin {
    DVEC3 current;      /* 0x00 */
    DVEC3 reference;    /* 0x18 */
    V3 current_float;   /* 0x30 */
    char pad3C[0xD8 - 0x3C];
    V3 delta;           /* 0xD8 */
    char padE4[0x16C - 0xE4];
    unsigned char flag; /* 0x16C */
} GcsOrigin;

extern GcsOrigin g_gcs_world;

extern float dptofp(double v);
extern double dpsub(double a, double b);

void GCSWORLD_SetOrigin__FPC5DVEC3b(const DVEC3 *position, int flag)
{
    GcsOrigin *self = &g_gcs_world;
    DVEC3 *reference = &self->reference;
    DVEC3 diff;
    V3 *cur;
    float fx;
    float fy;
    float fz;

    self->current = *position;
    fx = dptofp(self->current.x);
    fy = dptofp(self->current.y);
    fz = dptofp(self->current.z);
    cur = &self->current_float;
    cur->x = fx;
    cur->z = fz;
    cur->y = fy;

    diff.x = dpsub(position->x, self->reference.x);
    diff.y = dpsub(position->y, reference->y);
    diff.z = dpsub(position->z, reference->z);
    fx = dptofp(diff.x);
    fy = dptofp(diff.y);
    fz = dptofp(diff.z);
    self->flag = flag;
    cur = &self->delta;
    cur->z = fz;
    cur->x = fx;
    cur->y = fy;
}
