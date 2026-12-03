struct AMtx;

extern void Mul__4AMtxRC4AMtxT1(struct AMtx *output, const struct AMtx *left,
    const struct AMtx *right);

struct AMtx *Mul__4AMtxRC4AMtx(struct AMtx *matrix, const struct AMtx *transform)
{
    Mul__4AMtxRC4AMtxT1(matrix, matrix, transform);
    return matrix;
}
