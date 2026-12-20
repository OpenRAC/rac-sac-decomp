/* UpdateExternalData__20ApeAnimChannelVector -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies a pending channel vector to the external matrix when the channel
 * is in the matching mode, then clears the pending flag.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAnimChannelVector {
    unsigned char pad_00[0x4];          /* 0x00 */
    unsigned char *mtx;                 /* 0x04 external matrix */
    unsigned char pad_08[0x4];          /* 0x08 */
    unsigned char dirty;                /* 0x0C pending update flag */
    unsigned char pad_0D[0x1B];         /* 0x0D */
    unsigned int mode;                  /* 0x28 */
    unsigned char pad_2C[0x4];          /* 0x2C */
    float vec[4];                       /* 0x30 */
} ApeAnimChannelVector;

extern void PostScale__4AMtxRC5AVec3(void *mtx, const float *v);

void UpdateExternalData__20ApeAnimChannelVector(ApeAnimChannelVector *self)
{
    if (self->dirty) {
        if (self->mode == 0x04B1112A) {
            float *v = &self->vec[0];

            if (self->vec[0] != 1.0f && self->vec[1] != 1.0f && self->vec[2] != 1.0f) {
                if (self->mtx != 0) {
                    PostScale__4AMtxRC5AVec3(self->mtx, v);
                }
            }
        }
        if (self->mode == 0x13634) {
            if (self->mtx != 0) {
                *(u128 *)(self->mtx + 0x30) = *(u128 *)&self->vec[0];
            }
        }
        self->dirty = 0;
    }
}
