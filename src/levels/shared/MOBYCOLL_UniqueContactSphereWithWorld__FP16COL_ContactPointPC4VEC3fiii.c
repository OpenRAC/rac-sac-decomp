/* MOBYCOLL_UniqueContactSphereWithWorld__FP16COL_ContactPointPC4VEC3fiii -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the sphere's contacts with the world and keeps, for each general
 * direction, only the nearest one. Returns the number of contacts written.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 row[3];
} MATRIX3;

typedef struct {
    VEC3 normal;            /* 0x00 */
    float dist;             /* 0x0C */
} COL_ContactPoint;

#define MAX_CONTACTS 6
#define NO_CONTACT 1.00000002e+30f
#define EPSILON 9.53674316e-07f

extern MATRIX3 g_identityMatrix3;
extern void MOBYCOLL_ContactSphereWithWorld__FP16COL_ContactPointPC7MATRIX3PC4VEC3fiii(COL_ContactPoint *out, MATRIX3 *axes, VEC3 *center, float radius, int a, int b, int c);

static __inline__ float Dot(VEC3 *a, VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void ClearContacts(COL_ContactPoint *p, COL_ContactPoint *end)
{
    for (; p != end; p++) {
        p->dist = NO_CONTACT;
    }
}

int MOBYCOLL_UniqueContactSphereWithWorld__FP16COL_ContactPointPC4VEC3fiii(COL_ContactPoint *out, VEC3 *center, float radius, int a, int b, int c)
{
    COL_ContactPoint hits[MAX_CONTACTS];
    COL_ContactPoint *hit;
    COL_ContactPoint *p;
    COL_ContactPoint *last;
    COL_ContactPoint *end;
    int covered;

    ClearContacts(hits, hits + MAX_CONTACTS);
    MOBYCOLL_ContactSphereWithWorld__FP16COL_ContactPointPC7MATRIX3PC4VEC3fiii(hits, &g_identityMatrix3, center, radius, a, b, c);
    last = out;
    end = hits + MAX_CONTACTS;
    for (hit = hits; hit != end; hit++) {
        if (hit->dist == NO_CONTACT || hit->dist < EPSILON) {
            continue;
        }
        covered = 0;
        p = out;
        while (p != last) {
            if (!(Dot(&hit->normal, &p->normal) > EPSILON)) {
                p++;
                continue;
            }
            if (p->dist < hit->dist) {
                covered = 1;
                break;
            }
            p++;
        }
        if (covered) {
            continue;
        }
        p = out;
        while (p != last) {
            if (Dot(&hit->normal, &p->normal) > EPSILON) {
                last--;
                *p = *last;
            } else {
                p++;
            }
        }
        *last = *hit;
        last++;
    }
    return last - out;
}
