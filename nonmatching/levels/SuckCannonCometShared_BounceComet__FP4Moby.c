/* SuckCannonCometShared_BounceComet__FP4Moby -- 552 bytes. LEVEL11.REL 0x14A340 (1 placement).
 *
 * Not a match. Profile rac5-gnu-ee-trial:-O2 -G0.
 * First difference: body byte 0x84; 2 of 138 words differ.
 * Adjacent instructions are swapped: retail loads the constant 2 into its
 * saved register before moving the address of the hit array into the
 * argument register, whereas the compiled code does the argument move
 * first. Everything else matches. Mismatch class: instruction scheduling.
 *
 * Searches for nearby moby targets that are not in the ignore list and, if
 * one is found, aims the direction vector at it, normalises it and sets the
 * state to 2; if the search returns no moby at all, it rotates the
 * direction by a random angle about the vertical axis and flips it.
 *
 * Reopen by giving the state value its own local that is stored on the hit
 * path only, or by a shared exit label reached from the hit branch, so the
 * constant is created before the array address is copied. Keep the state
 * store on the hit path, since setting it before the search changes
 * behavior when nothing is found. Also worth trying the ignore-list scan
 * written as a pointer walk rather than an indexed inner loop.
 */
extern float sqrtf(float x);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char pad0[0x10];
    Vec3 dir;
    unsigned char pad1C[0x14];
    void *ignored[3];
    unsigned char pad3C[0x4];
    unsigned char state;
} MoveState;

typedef struct {
    unsigned char pad0[0x30];
    Vec3 pos;
    unsigned char pad3C[0x1C];
    MoveState *move;
} Obj;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(void **out, int max, Vec3 *pos, int a3, int a4, int a5, int a6, float range);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(void *obj, Vec3 *out, int a2, int a3);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(void *a, void *b, float angle);

void SuckCannonCometShared_BounceComet__FP4Moby(Obj *o)
{
    void *hits[4];
    Vec3 targetPos;
    MoveState *st = o->move;
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(hits, 3, &o->pos, 0x129, 0x101, 0x22, 1, 10.0f);

    if (count != 0) {
        int i;
        for (i = 0; i < count; i++) {
            unsigned int j;
            for (j = 0; j < 3; j++) {
                if (hits[i] != st->ignored[j]) {
                    Vec3 *dir = &st->dir;
                    Vec3 *pos = &o->pos;
                    float lenSq;
                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(hits[i], &targetPos, 0, 0);
                    st->dir.x = targetPos.x - o->pos.x;
                    dir->y = targetPos.y - pos->y;
                    dir->z = targetPos.z - pos->z;
                    lenSq = st->dir.x * st->dir.x + dir->y * dir->y + dir->z * dir->z;
                    if (!(lenSq < 9.5367431640625e-07f)) {
                        float inv = 1.0f / sqrtf(lenSq);
                        st->dir.x *= inv;
                        dir->y *= inv;
                        dir->z *= inv;
                    }
                    st->state = 2;
                    return;
                }
            }
        }
    } else {
        float angle = (float)rand() * 4.656612873077392578125e-10f * 0.52359879f + 0.52359879f;
        Vec3 *dir = &st->dir;
        (void)rand();
        VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(dir, dir, angle);
        st->dir.x = -st->dir.x;
        dir->y = -dir->y;
        dir->z = -dir->z;
    }
}
