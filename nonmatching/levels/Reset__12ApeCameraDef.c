/* Reset__12ApeCameraDef -- 160 bytes. FE.REL 0x0B3BD8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x74; 6 of 40 words differ.
 * Everything matches except the identity matrix copy. Both versions issue
 * the four quadword loads before the four stores, but the compiled code
 * assigns the four 16-byte blocks of the matrix to the temporaries in a
 * different order, so the loads and matching stores come out in a different
 * sequence. This is scheduling and register order.
 *
 * Resets a camera definition: clears its bounding box, copies the zero
 * vector, zeroes flag and state words, and loads the identity matrix into
 * the 64-byte matrix field.
 *
 * Reopen with the matrix copied as a single 64-byte aggregate assignment
 * (the matrix type's own copy) instead of four separate wide temporaries,
 * letting the compiler generate the block move.
 */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

extern void Reset__8ApeAABoxRC5AVec3(void *box, const void *pt);
extern char _10AVec3Const$ZERO[];
extern char _10AVec4Const$ZERO[];
extern char _9AMtxConst$IDENTITY[];

typedef struct ApeCameraDef {
    char pad_00[0x10];          /* 0x00 */
    char box[0x20];             /* 0x10 AABox */
    float vec4[4];              /* 0x30 AVec4 */
    unsigned char flag40;       /* 0x40 */
    char pad_41[0x1F];          /* 0x41 */
    int field60;                /* 0x60 */
    int field64;                /* 0x64 */
    int field68;                /* 0x68 */
    int field6C;                /* 0x6C */
    char mtx70[0x40];           /* 0x70 AMtx44 */
    int fieldB0;                /* 0xB0 */
} ApeCameraDef;

void Reset__12ApeCameraDef(ApeCameraDef *self)
{
    float *src;
    float *dst;
    u128 *m;
    const u128 *id;
    u128 r0;
    u128 r1;
    u128 r2;
    u128 r3;

    Reset__8ApeAABoxRC5AVec3(self->box, _10AVec3Const$ZERO);
    src = (float *)_10AVec4Const$ZERO;
    dst = self->vec4;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    self->field60 = 0;
    self->field64 = 0;
    self->flag40 = 0;
    self->field68 = 0;
    self->field6C = 0;
    m = (u128 *)self->mtx70;
    id = (const u128 *)_9AMtxConst$IDENTITY;
    r0 = id[0];
    r3 = id[3];
    r1 = id[1];
    r2 = id[2];
    m[0] = r0;
    m[3] = r3;
    m[1] = r1;
    m[2] = r2;
    self->fieldB0 = 0;
}
