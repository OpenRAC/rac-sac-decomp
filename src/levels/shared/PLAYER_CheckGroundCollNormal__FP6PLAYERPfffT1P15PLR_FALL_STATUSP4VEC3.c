/* PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3 -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray down from the player, records the surface found below him and
 * returns how he stands on it: 0 on the ground, 1 in the air, 5 to 7 for the
 * special surfaces. Also reports the ground height, normal and fall status.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x34];
    float height;           /* 0x34 */
} Moby;

typedef struct {
    VEC3 normal;            /* 0x00 */
    unsigned short flags;   /* 0x0C */
    unsigned short type;    /* 0x0E */
    Moby *moby;             /* 0x10 */
    int hitKind;            /* 0x14 */
} CollSurfaceInfo;

typedef struct {
    unsigned int signature;
    int unk_04[3];
} CollSurfaceTypeDef;

typedef int PLR_FALL_STATUS;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;               /* 0x030 */
    char pad_03C[0x1B0];
    VEC3 up;                /* 0x1EC */
    char pad_1F8[0x31];
    unsigned char hasGround;    /* 0x229 */
    char pad_22A[0x2];
    Moby *ground;           /* 0x22C */
    Moby *lastGround;       /* 0x230 */
    float groundMobyHeight; /* 0x234 */
    float groundHeight;     /* 0x238 */
    VEC3 groundOffset;      /* 0x23C */
    CollSurfaceInfo surface;    /* 0x248 */
    char pad_260[0x4];
    int flags;              /* 0x264 */
} PLAYER;

extern float D_L01_002D7CC4;
extern unsigned int D_L01_003B5E2C;
extern const char D_L01_002B8600[];    /* "NoIk" */
extern CollSurfaceTypeDef *G_collisionSurfaceTypeDefs;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *info, const VEC3 *start, float length, int mask, int ignore);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern PLR_FALL_STATUS PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb(
    PLAYER *self, float *height, float *waterHeight, unsigned short surfaceFlags, unsigned char *changed);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int IsStatus(PLR_FALL_STATUS status, PLR_FALL_STATUS wanted)
{
    return status == wanted;
}

int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    PLAYER *self, float *outHeight, float tolerance, float rayHeight, float *waterHeight,
    PLR_FALL_STATUS *status, VEC3 *outNormal)
{
    VEC3 start;
    float hitHeight;
    float height;
    CollSurfaceInfo *surface;
    unsigned char hit;

    rayHeight *= self->up.y;
    if (rayHeight < 0.05f) {
        rayHeight = 0.05f;
    }
    if (self->ground != 0) {
        self->lastGround = self->ground;
    }
    self->ground = 0;
    if (status != 0) {
        *status = 4;
    }

    Copy(&start, &self->pos);
    start.y += rayHeight;
    surface = &self->surface;
    hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
            &hitHeight, surface, &start, start.y - D_L01_002D7CC4, 0x78, 0);
    if (hit) {
        self->hasGround = 1;
        self->groundHeight = hitHeight - rayHeight;
        Copy(&self->groundOffset, &self->pos);
        self->groundOffset.y -= self->groundHeight;
        height = start.y - hitHeight;
        *outHeight = height;
        if (outNormal != 0) {
            Copy(outNormal, &surface->normal);
        }

        if (G_collisionSurfaceTypeDefs[surface->type].signature == SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002B8600)) {
            self->flags &= ~1;
        }

        if (surface->flags & 1) {
            if (hitHeight - (rayHeight + 0.0f) <= tolerance) {
                *outHeight = start.y - hitHeight + 0.0f;
                return 5;
            }
            return 1;
        }
        if (surface->flags & 0x40) {
            return 6;
        }
        if (G_collisionSurfaceTypeDefs[surface->type].signature == D_L01_003B5E2C) {
            if (hitHeight - (rayHeight + 0.0f) <= tolerance) {
                *outHeight = start.y - hitHeight + 0.0f;
                return 7;
            }
            return 1;
        }

        if (status != 0) {
            if (surface->flags & 4) {
                *status = 3;
            } else {
                *status = PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb(self, &height, waterHeight, surface->flags, 0);
                *outHeight = height;
            }
        }
        if (surface->hitKind == 2) {
            self->ground = surface->moby;
            self->groundMobyHeight = surface->moby->height;
        }
        if (hitHeight - (rayHeight + 0.0f) <= tolerance || (self->flags & 0x200000)) {
            *outHeight = height + 0.0f;
        } else {
            return 1;
        }
    } else {
        self->hasGround = 0;
        *outHeight = self->pos.y;
        if (status != 0) {
            *status = PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb(self, outHeight, waterHeight, 0, 0);
            if (!IsStatus(*status, 2)) {
                *outHeight -= 100.0f;
            }
        }
        return 1;
    }
    return 0;
}
