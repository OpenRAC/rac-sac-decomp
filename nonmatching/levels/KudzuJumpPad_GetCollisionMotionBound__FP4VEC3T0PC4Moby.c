/* KudzuJumpPad_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 116 bytes. LEVEL23.REL 0x0C5AB8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2C; 7 of 29 words differ.
 * Retail loads the centre components in the order x, z, y into three float
 * registers, while the compiled code loads them in memory order x, y, z, so
 * the float register assignment and the order of the stores to both vectors
 * differ. Everything else, including the final subtraction, matches.
 * Mismatch class is float register allocation and load order.
 *
 * Gets the object's collision centre, writes it to both output vectors,
 * lowers the first vector's y by 1.0, and returns 1.
 *
 * Reopen with the locals read from the centre in the order x, z, y (the
 * source currently reads y before z) so the loads follow retail's order,
 * and keep the stores to the first vector in x, y, z order and the second
 * in x, z, y order.
 */
typedef struct V3 {
    float x, y, z;
} V3;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(V3 *out, const void *moby);

int KudzuJumpPad_GetCollisionMotionBound__FP4VEC3T0PC4Moby(V3 *first, V3 *second, const void *moby)
{
    V3 center;
    float x, y, z;

    MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, moby);
    x = center.x;
    y = center.y;
    z = center.z;
    first->x = x;
    first->y = y;
    first->z = z;
    second->x = x;
    second->z = z;
    second->y = y;
    first->y = first->y - 1.0f;
    return 1;
}
