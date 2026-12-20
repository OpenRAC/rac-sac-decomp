/* Copy__11ApeIDefBaseRC11ApeIDefBase -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the shared fields of a definition: two 16-byte blocks, four floats,
 * the name string and three words, then clones the attached sub-definition
 * (when present) through its virtual clone entry.
 */

typedef unsigned int Vec16 __attribute__((mode(TI)));

typedef struct ApeIDefSubVt {
    char pad_00[0x18];
    short adjust;                   /* 0x18 */
    char pad_1A[0x2];
    void *(*clone)(void *self);     /* 0x1C */
} ApeIDefSubVt;

typedef struct ApeIDefSub {
    ApeIDefSubVt *vt;               /* 0x00 */
} ApeIDefSub;

typedef struct ApeIDefBase {
    char pad_00[0x10];
    Vec16 block_10;                 /* 0x10 */
    Vec16 block_20;                 /* 0x20 */
    float vec_30[4];                /* 0x30 */
    char name_40[0x20];             /* 0x40 */
    int word_60;                    /* 0x60 */
    int word_64;                    /* 0x64 */
    int word_68;                    /* 0x68 */
    ApeIDefSub *sub_6C;             /* 0x6C */
} ApeIDefBase;

extern char *Strcpy__9ApeStringPcPCc(char *dest, const char *src);

void Copy__11ApeIDefBaseRC11ApeIDefBase(ApeIDefBase *self, const ApeIDefBase *src)
{
    ApeIDefSub *sub;
    float *dv;
    const float *sv;

    dv = self->vec_30;
    sv = src->vec_30;
    self->block_10 = src->block_10;
    self->block_20 = src->block_20;
    dv[0] = sv[0];
    dv[1] = sv[1];
    dv[2] = sv[2];
    dv[3] = sv[3];
    Strcpy__9ApeStringPcPCc(self->name_40, src->name_40);
    self->word_60 = src->word_60;
    self->word_64 = src->word_64;
    self->word_68 = src->word_68;
    sub = src->sub_6C;
    if (sub != 0) {
        self->sub_6C = (ApeIDefSub *)sub->vt->clone((char *)sub + sub->vt->adjust);
    }
}
