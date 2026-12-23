/* func_L03_1369A0 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the objects within a radius of a point and sorts the ones of three
 * classes into three lists of at most 8, 16 and 32 entries. Starts with empty
 * lists and ignores objects of other classes.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_058778.c.
 */

struct Info {
    char pad0[0x30];
    unsigned int key;
};

struct Item {
    char pad0[0x40];
    struct Info *info;
};

struct Lists {
    struct Item *l0[8];
    unsigned int n0;
    struct Item *l1[16];
    unsigned int n1;
    struct Item *l2[32];
    unsigned int n2;
};

extern unsigned int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);

void func_L03_1369A0(struct Lists *s, const float *position, float range)
{
    struct Item *buf[64];
    struct Item **pp;
    struct Item **end;
    int n;

    s->n0 = 0;
    s->n1 = 0;
    s->n2 = 0;
    n = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(buf, 0x40, position, 0x1C7F, 0x1411, range, 0x10, 0);
    end = buf + n;
    for (pp = buf; pp != end; pp++) {
        struct Item *p;

        p = *pp;
        switch (p->info->key) {
        case 0x5E139936:
            if (s->n0 < 8) {
                s->l0[s->n0] = p;
                s->n0 = s->n0 + 1;
            }
            break;
        case 0x2A3547B7:
            if (s->n1 < 16) {
                s->l1[s->n1] = p;
                s->n1 = s->n1 + 1;
            }
            break;
        case 0x663778B5:
            if (s->n2 < 32) {
                s->l2[s->n2] = p;
                s->n2 = s->n2 + 1;
            }
            break;
        }
    }
}
