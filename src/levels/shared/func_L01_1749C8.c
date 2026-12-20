/* func_L01_1749C8 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_0F5B40.c (commit 3470a58cb).
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct { float m[16]; } Mat4;
typedef struct { float m[3][4]; } Mat3;
typedef struct { float v[3]; } Direction3;

typedef struct {
    unsigned char pad_00[4];
    Vec3 position;
    Direction3 direction;
    unsigned char pad_1C[8];
} Record;

typedef struct Node {
    unsigned char pad_00[4];
    struct Node *next;
    Record *records;
    unsigned short first;
    unsigned short count;
} Node;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *dst, Mat4 *transform, Vec3 *src);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Direction3 *dst, Mat3 *transform, Direction3 *src);

void func_L01_1749C8(Node *head, Mat4 *transform)
{
    Node *node;

    for (node = head->next; node != head; node = node->next) {
        Record *record = node->records + node->first;
        Record *end = record + node->count;

        do {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&record->position, transform, &record->position);
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&record->direction, (Mat3 *)transform, &record->direction);
            record++;
        } while (record != end);
    }
}
