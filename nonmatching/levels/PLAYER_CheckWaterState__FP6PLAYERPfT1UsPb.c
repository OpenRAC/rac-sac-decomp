/* PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb -- 268 bytes. LEVEL1.REL 0x17CF68 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC8; 3 of 67 words differ.
 * The two branches and the shared tail are laid out slightly differently:
 * the branch taken after a ray hit lands one word later than in retail, and
 * in the final shared tail the attempt places the return-value constant
 * before the height store, whereas retail does the store first and puts the
 * constant in the branch delay slot. Branch layout and delay-slot
 * scheduling mismatch.
 *
 * Checks whether the player is in water: if the level water query hits, it
 * sets the stored height to the water value written to the second output
 * pointer minus 1000 and returns 2; otherwise, when a flag is set and a
 * second output pointer is present, it casts a ray down from just below the
 * height to find ground, stores the height minus the ground (or 1000) and
 * returns 2, else returns 1.
 *
 * Reopen with the ray-hit result folded into one conditional expression for
 * the subtracted value (so only a single store to the height remains), or
 * with the two outcomes written as separate store-and-return arms, which
 * would change how the shared tail is formed.
 */
typedef struct {
    float x, y, z, w;
} V3;

typedef struct {
    float n[3];
    unsigned short flags;
    char pad[0x12];
} Hit;

typedef struct {
    char pad0[0x30];
    float x;
    float y;
    float z;
} PLAYER;

extern float D_L01_002D7CC4;
extern int GU_CheckLevelWater__FfPf(float f, float *out);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float f, V3 *a, Hit *b, V3 *c, int d, int e);

int PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb(PLAYER *self, float *pf, float *pg, unsigned short flags, unsigned char *pb)
{
    V3 pos;
    Hit hit;
    V3 res;
    float f0;
    float f1;

    flags = flags & 0xFFFF;
    if (GU_CheckLevelWater__FfPf(*pf, pg) != 0) {
        *pf = *pg - 1000.0f;
        return 2;
    }
    if ((flags & 8) != 0 && pg != 0) {
        *pg = *pf;
        pos.x = self->x;
        pos.y = *pf - 9.999999747378752e-06f;
        pos.z = self->z;
        if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(pos.y - D_L01_002D7CC4, &res, &hit, &pos, 0x68, 0)) {
            f0 = pos.y; f1 = res.x;
        } else {
            f1 = 1000.0f; f0 = pos.y;
        }
        *pf = f0 - f1;
        return 2;
    }
    return 1;
}
