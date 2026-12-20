/* CollisionController_PlayerCollision__FP19ColCtrlr_UpdateDataUi -- 640 bytes. LEVEL4.REL 0x0CE528 (5 placements).
 *
 * Not a match. Profile rac5-gnu-ee-trial:-O2 -G0.
 * First difference: body byte 0x70; 4 of 160 words differ.
 * The only difference is the branch form of the player-mode test. Retail
 * compares the mode type with 1 by an xor followed by a branch-on-zero and
 * loads the type before the constant is needed; the attempt materializes
 * the constant 1 and uses a compare-and-branch. Branch layout and
 * instruction selection class; the rest of the function matches.
 *
 * For each listed actor, pushes it out of a circle around the active player
 * in the horizontal plane; the radius comes from the actor's collision
 * record plus a margin that depends on first-person mode and the player's
 * mode.
 *
 * Reopen with the mode test expressed in a form that naturally yields the
 * xor (for example comparing a local of a different signedness, an enum, or
 * merging the test with the second compare differently); the Pokitaru
 * source this was adapted from may show the original expression.
 */
extern float sqrtf(float x);

typedef struct Rec2 {
    char pad_00[4];
    float a;
    char pad_08[4];
    float b;
    char pad_10[4];
    float rad;
} Rec2;

typedef struct Rec1 {
    char pad_00[4];
    Rec2 *r2;
} Rec1;

typedef struct Rec {
    char pad_00[0xC];
    Rec1 *r1;
    char pad_10[0x24];
} Rec;

typedef struct Desc {
    char pad_00[4];
    Rec *recs;
} Desc;

typedef struct Actor {
    float m[16];
    Desc *desc;
    unsigned char idx;
} Actor;

typedef struct Ent {
    Actor **h;
    float pos[3];
    char pad_10[0x10];
} Ent;

typedef struct PlayerMode {
    char pad_00[0x44];
    int type;
} PlayerMode;

typedef struct PLAYER {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x574 - 0x3C];
    PlayerMode *mode;
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float G_AtVector[3];

static __inline__ float DistSqXZ(float *a, float *b)
{
    float dx;
    float dz;

    dx = a[0] - b[0];
    dz = a[2] - b[2];
    return dx * dx + dz * dz;
}

static __inline__ void MulAddXZ(float *out, float *base, float *axis, float s)
{
    out[0] = base[0] + axis[0] * s;
    out[1] = base[2] + axis[2] * s;
}

static __inline__ void AddXZ(float *out, float *axis, float s)
{
    out[0] = out[0] + axis[0] * s;
    out[1] = out[1] + axis[2] * s;
}

static __inline__ void SubXZ(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[2];
}

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);

void CollisionController_PlayerCollision__FP19ColCtrlr_UpdateDataUi(Ent *list, unsigned int n)
{
    float margin;
    unsigned int i;
    Ent *e;
    Actor *a;
    Actor **h;
    PLAYER *g;
    Rec1 *r1;
    Rec2 *r2;
    float *pos;
    float *pos2;
    float d[2];
    float p[2];
    float rad;
    float d2;
    float dist;
    float pen;
    int type;

    margin = 0.62f;
    if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer) != 0) {
        margin = 0.82f;
    } else {
        if (g_pActivePlayer->mode->type == 1 || g_pActivePlayer->mode->type == 4)
            margin = 0.1f;
    }
    i = 0;
    if (i < n) {
        e = list;
        do {
            h = e->h;
            a = *h;
            pos = &a->m[12];
            if (0.0001f < DistSqXZ(e->pos, pos)) {
                r1 = a->desc->recs[a->idx].r1;
                r2 = r1->r2;
                MulAddXZ(p, pos, a->m, r2->a);
                AddXZ(p, &a->m[8], r2->b);
                g = g_pActivePlayer;
                SubXZ(d, p, g->pos);
                d2 = d[0] * d[0] + d[1] * d[1];
                rad = r1->r2->rad + margin;
                if (d2 < rad * rad) {
                    dist = sqrtf(d2);
                    pen = rad - dist;
                    pos2 = &(*h)->m[12];
                    if (1e-05f < dist) {
                        pen = pen / dist;
                        pos2[0] = pos2[0] + d[0] * pen;
                        pos2[2] = pos2[2] + d[1] * pen;
                    } else {
                        pos2[0] = pos2[0] + G_AtVector[0] * pen;
                        pos2[2] = pos2[2] + G_AtVector[2] * pen;
                    }
                }
            }
            i++;
            e++;
        } while (i < n);
    }
}
