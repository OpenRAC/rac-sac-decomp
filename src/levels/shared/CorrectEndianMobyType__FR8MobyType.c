/* CorrectEndianMobyType__FR8MobyType -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of a moby type: its words, its handler pointers and
 * the two half words at the end.
 */

typedef struct MobyType {
    unsigned int field_00;      /* 0x00 */
    unsigned int field_04;      /* 0x04 */
    unsigned int field_08;      /* 0x08 */
    unsigned int field_0C;      /* 0x0C */
    void *info;                /* 0x10 */
    void *init;                /* 0x14 */
    void *term;                /* 0x18 */
    void *update;              /* 0x1C */
    void *damage;              /* 0x20 */
    void *save;                /* 0x24 */
    void *load;                /* 0x28 */
    void *sync;                /* 0x2C */
    unsigned int field_30;      /* 0x30 */
    unsigned int field_34;      /* 0x34 */
    unsigned int field_38;      /* 0x38 */
    unsigned int field_3C;      /* 0x3C */
    unsigned int field_40;      /* 0x40 */
    unsigned int field_44;      /* 0x44 */
    int field_48;               /* 0x48 */
    unsigned short field_4C;    /* 0x4C */
    unsigned short field_4E;    /* 0x4E */
} MobyType;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static __inline__ void Reverse32(unsigned int *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

union Word16 {
    unsigned short value;
    struct {
        unsigned short b0 : 8;
        unsigned short b1 : 8;
    } bytes;
};

static __inline__ void Reverse16(unsigned short *field)
{
    union Word16 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b1 = p[0];
    w.bytes.b0 = p[1];
    *field = w.value;
}

extern void ApeEndianSwap__H1ZC12MobyTypeInfo_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFP4Moby_10STD_STATUS_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFP4Moby_v_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFP4Mobyf_v_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4PC4VEC4P4Moby_10DamageInfo_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFPC4MobyPv_v_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFP4MobyPvUi_v_RPX01_v(void **pointer);
extern void ApeEndianSwap__H1ZFP4MobyPC6PLAYERP12MobySyncType_v_RPX01_v(void **pointer);

void CorrectEndianMobyType__FR8MobyType(MobyType *type)
{
    Reverse32(&type->field_00);
    Reverse32(&type->field_04);
    Reverse32(&type->field_08);
    Reverse32(&type->field_0C);
    ApeEndianSwap__H1ZC12MobyTypeInfo_RPX01_v(&type->info);
    ApeEndianSwap__H1ZFP4Moby_10STD_STATUS_RPX01_v(&type->init);
    ApeEndianSwap__H1ZFP4Moby_v_RPX01_v(&type->term);
    ApeEndianSwap__H1ZFP4Mobyf_v_RPX01_v(&type->update);
    ApeEndianSwap__H1ZFP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4PC4VEC4P4Moby_10DamageInfo_RPX01_v(&type->damage);
    ApeEndianSwap__H1ZFPC4MobyPv_v_RPX01_v(&type->save);
    ApeEndianSwap__H1ZFP4MobyPvUi_v_RPX01_v(&type->load);
    ApeEndianSwap__H1ZFP4MobyPC6PLAYERP12MobySyncType_v_RPX01_v(&type->sync);
    Reverse32(&type->field_30);
    Reverse32(&type->field_34);
    Reverse32(&type->field_38);
    Reverse32(&type->field_3C);
    Reverse32(&type->field_40);
    Reverse32(&type->field_44);
    Reverse16(&type->field_4C);
    Reverse16(&type->field_4E);
}
