/* __4AMtxRC5AQuatRC5AVec3 -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a transform from a rotation quaternion and a translation: the rotation
 * rows and the translation are gathered in a local matrix, which is then copied
 * row by row and the object returned. The fourth component of the rotation rows
 * is never set and is copied as it is. The retail code also stores all four
 * rows in the local matrix, which has no use after the copy.
 */

typedef struct AVec3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec3;

typedef struct AMtx33 {
    AVec3 row[3];               /* 0x00 */
} AMtx33;

typedef struct AMtx {
    AVec3 row[4];               /* 0x00 */
} AMtx;

typedef struct AQuat {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} AQuat;

AMtx *__4AMtxRC5AQuatRC5AVec3(AMtx *self, const AQuat *q, const AVec3 *pos)
{
    AMtx result;
    AMtx33 rot;

    rot.row[0].x = 1.0f - 2.0f * (q->y * q->y + q->z * q->z);
    rot.row[1].x = 2.0f * (q->x * q->y - q->w * q->z);
    rot.row[2].x = 2.0f * (q->x * q->z + q->w * q->y);
    rot.row[1].y = 1.0f - 2.0f * (q->x * q->x + q->z * q->z);
    rot.row[2].y = 2.0f * (q->y * q->z - q->w * q->x);
    rot.row[2].z = 1.0f - 2.0f * (q->x * q->x + q->y * q->y);
    rot.row[0].y = 2.0f * (q->x * q->y + q->w * q->z);
    rot.row[0].z = 2.0f * (q->x * q->z - q->w * q->y);
    rot.row[1].z = 2.0f * (q->y * q->z + q->w * q->x);
    result.row[0] = rot.row[0];
    result.row[1] = rot.row[1];
    result.row[2] = rot.row[2];
    result.row[3] = *pos;
    self->row[0] = result.row[0];
    self->row[1] = result.row[1];
    self->row[2] = result.row[2];
    self->row[3] = result.row[3];
    return self;
}
