/* FireCard_Start__FP8FireCardPC14FireCardConfigPC7MATRIX4b -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts every card of a fire: places it at the origin of the matrix, links it
 * to its configuration and gives it its first values.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[3];
    VEC3 pos;               /* 0x30 */
    float w;
} MATRIX4;

typedef struct {
    char pad_00[0x2C];
    unsigned int count;     /* 0x2C */
} FireCardConfig;

typedef struct {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x1C];
    const FireCardConfig *config;   /* 0x28 */
    const MATRIX4 *matrix;          /* 0x2C */
    char pad_30[0x1E];
    unsigned char unk_4E;
    unsigned char unk_4F;
} FireCard;

extern int func_L03_148DE8(FireCard *card);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void FireCard_Start__FP8FireCardPC14FireCardConfigPC7MATRIX4b(FireCard *self, const FireCardConfig *config, const MATRIX4 *matrix, int unk_4E)
{
    unsigned int i;

    for (i = 0; i < config->count; i++) {
        FireCard *card = &self[i];

        CopyVector(&card->pos, &matrix->pos);
        card->config = config;
        card->matrix = matrix;
        card->unk_4E = unk_4E;
        func_L03_148DE8(card);
    }
}
