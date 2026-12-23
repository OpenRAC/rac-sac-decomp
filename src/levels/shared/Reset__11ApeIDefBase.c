/* Reset__11ApeIDefBase -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a definition: empty box at the origin, zero vector and cleared state.
 */

typedef struct AVec3 { float x, y, z, w; } AVec3;
typedef struct AVec4 { float x, y, z, w; } AVec4;
typedef struct ApeAABox { AVec3 min, max; } ApeAABox;

typedef struct ApeIDefBase {
    char pad_00[0x10];
    ApeAABox box;               /* 0x10 */
    AVec4 vector;               /* 0x30 */
    unsigned char unk_40;       /* 0x40 */
    char pad_41[0x1F];
    int unk_60;                 /* 0x60 */
    int unk_64;                 /* 0x64 */
    int unk_68;                 /* 0x68 */
    int unk_6C;                 /* 0x6C */
} ApeIDefBase;

extern const AVec3 _10AVec3Const$ZERO;
extern const AVec4 _10AVec4Const$ZERO;

void Reset__8ApeAABoxRC5AVec3(ApeAABox *self, const AVec3 *point);

static __inline__ void CopyVec4(AVec4 *out, const AVec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Reset__11ApeIDefBase(ApeIDefBase *self)
{
    Reset__8ApeAABoxRC5AVec3(&self->box, &_10AVec3Const$ZERO);
    CopyVec4(&self->vector, &_10AVec4Const$ZERO);
    self->unk_60 = 0;
    self->unk_64 = 0;
    self->unk_40 = 0;
    self->unk_68 = 0;
    self->unk_6C = 0;
}
