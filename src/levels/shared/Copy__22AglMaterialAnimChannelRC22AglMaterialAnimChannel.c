/* Copy__22AglMaterialAnimChannelRC22AglMaterialAnimChannel -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies one material animation channel into another: the eight leading
 * floats, three fields of the packed flag word (its upper 12 bits keep their
 * value), then the three trailing floats.
 */

struct AglMaterialAnimChannel {
    float v00;                  /* 0x00 */
    float v04;                  /* 0x04 */
    float v08;                  /* 0x08 */
    float v0C;                  /* 0x0C */
    float v10;                  /* 0x10 */
    float v14;                  /* 0x14 */
    float v18;                  /* 0x18 */
    float v1C;                  /* 0x1C */
    unsigned int fieldA : 4;    /* 0x20, bits 0..3 */
    unsigned int fieldB : 8;    /* 0x20, bits 4..11 */
    unsigned int fieldC : 8;    /* 0x20, bits 12..19 */
    unsigned int fieldD : 12;   /* 0x20, bits 20..31 */
    float v24;                  /* 0x24 */
    float v28;                  /* 0x28 */
    float v2C;                  /* 0x2C */
};

void Copy__22AglMaterialAnimChannelRC22AglMaterialAnimChannel(struct AglMaterialAnimChannel *self,
                                                             const struct AglMaterialAnimChannel *src)
{
    self->v00 = src->v00;
    self->v04 = src->v04;
    self->v08 = src->v08;
    self->v0C = src->v0C;
    self->v10 = src->v10;
    self->v14 = src->v14;
    self->v18 = src->v18;
    self->v1C = src->v1C;
    self->fieldA = src->fieldA;
    self->fieldB = src->fieldB;
    self->fieldC = src->fieldC;
    self->v24 = src->v24;
    self->v28 = src->v28;
    self->v2C = src->v2C;
}
