/* func_001129D8 -- 168 bytes.
 *
 * A function of the boot executable at 0x001129D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a vector about a unit axis by the angle whose sine and cosine are
 * given: the part along the axis stays, the rest is scaled by the cosine and
 * the cross product by the sine.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_129450.c.
 */

void func_001129D8(float *out, float *v, float *n, float sine, float cosine)
{
    float vx = v[0];
    float vy = v[1];
    float nx = n[0];
    float ny = n[1];
    float vz = v[2];
    float nz = n[2];
    float dot;
    float px;
    float rx;
    float cx;
    float py;
    float ry;
    float cy;
    float pz;
    float rz;
    float cz;

    dot = vx * nx + vy * ny + vz * nz;
    cx = ny * vz - nz * vy;
    cy = nz * vx - nx * vz;
    cz = nx * vy - ny * vx;
    px = nx * dot;
    py = ny * dot;
    pz = nz * dot;
    rx = vx - px;
    ry = vy - py;
    rz = vz - pz;
    out[0] = px + cosine * rx + sine * cx;
    out[1] = py + cosine * ry + sine * cy;
    out[2] = pz + cosine * rz + sine * cz;
}
