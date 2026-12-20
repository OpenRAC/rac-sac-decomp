/* SwarmManager_SetBeeHQ__FP4MobyP4VEC4 -- 188 bytes. LEVEL3.REL 0x124930 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x7E; 8 of 47 words differ.
 * The ray probe and the height adjustment match. In the final copy of the
 * three position components, retail reloads the x component through the
 * first float register and stores it as soon as the pair is loaded,
 * interleaving loads and stores; the compiled code loads components into
 * other float registers and issues all loads before the stores, so the
 * later stores differ in order and register. Mismatch class: register
 * allocation and load/store scheduling in the copy.
 *
 * Probes straight down from a given point, lifts the point's height onto
 * the surface when the probe hits within about 1.1 units, and stores the
 * resulting position into the object's position field.
 *
 * Reopen with the final copy written as a whole-struct assignment from the
 * local position to the destination (or the destination typed as the real
 * vector type), because retail's pattern of stores through a derived
 * address looks like a compiler-expanded struct copy.
 */
struct V3 {
    float x;
    float y;
    float z;
};

extern float D_L03_00302A44;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *t, void *info, struct V3 *pos, int a, int b, float f);

void SwarmManager_SetBeeHQ__FP4MobyP4VEC4(char *self, float *in)
{
    struct V3 pos;
    char info[0x20];
    float t;
    struct V3 *dst;

    pos.x = in[0];
    pos.y = in[1];
    pos.z = in[2];
    t = 0;
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&t, info, &pos, 0x28, 0, in[1] - D_L03_00302A44) & 0xFF) {
        if (t < 1.1f) {
            pos.y -= t - 1.1f;
        }
    }
    dst = (struct V3 *)(self + 0x30);
    dst->x = pos.x;
    dst->y = pos.y;
    dst->z = pos.z;
}
