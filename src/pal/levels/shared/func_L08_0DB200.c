/* func_L08_0DB200 -- 884 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps a hover vehicle on the ground: casts a ray along its up vector, snaps the
 * position to the surface or lets the vehicle fall, and returns what happened.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned char flags;            /* 0x0C */
    char pad_0D[3];
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct Vehicle {
    VEC3 up;                        /* 0x00 */
    char pad_0C[0x10];
    short airFrames;                /* 0x1C */
    unsigned char grounded;         /* 0x1E */
    char pad_1F[0x31];
    float fallSpeed;                /* 0x50 */
    char pad_54[4];
    float unk_58;                   /* 0x58 */
} Vehicle;

typedef struct VehicleConfig {
    char pad_00[0x28];
    float hoverHeight;              /* 0x28 */
    float rayOffset;                /* 0x2C */
    float rayLength;                /* 0x30 */
    float snapHeight;               /* 0x34 */
} VehicleConfig;

typedef struct Moby {
    char pad_00[0x58];
    Vehicle *state;                 /* 0x58 */
} Moby;

/* What the ground test did with the vehicle. */
enum {
    GROUND_NO_CHANGE,
    GROUND_LEFT,
    GROUND_LANDED,
    GROUND_LOST
};

extern const VEC3 G_UpVector;
extern float D_L08_0024E844;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *outHeight, CollSurfaceInfo *outInfo, const VEC3 *origin, float length, int flags, int arg6);
extern int VehicleCollision_UpdateGroundInvalidNormalCollision__FP7VehicleP4VEC3T1PC13VehicleConfig(Vehicle *vehicle, VEC3 *pos, VEC3 *normal, const VehicleConfig *config);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int IsValidGround(const CollSurfaceInfo *info)
{
    return !(unsigned char)(info->flags & 1);
}

/* Returns GROUND_LEFT when the vehicle was on the ground until now. */
static __inline__ int LeaveGround(Vehicle *vehicle)
{
    unsigned char grounded = vehicle->grounded;

    vehicle->grounded = 0;
    return grounded != 0;
}

int func_L08_0DB200(Moby *self, VEC3 *pos, VEC3 *normal, const VehicleConfig *config, unsigned int ignore, unsigned char *onGround)
{
    Vehicle *vehicle = self->state;
    int result = GROUND_NO_CHANGE;
    float offset = config->rayOffset;
    VEC3 start;
    VEC3 dir;
    CollSurfaceInfo info;
    CollSurfaceInfo floorInfo;
    float distance;
    float floorHeight;
    int hit;

    AddScaled(&start, pos, &vehicle->up, offset);
    Negate(&dir, &vehicle->up);
    if (onGround)
        *onGround = 0;
    hit = MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &start, &dir, config->rayLength + offset, 0x38, 0, 0, ignore);
    if (hit && vehicle->fallSpeed <= 0.0f) {
        vehicle->airFrames = 0;
        if (!vehicle->grounded && distance > offset + config->hoverHeight + config->snapHeight) {
            Copy(normal, &G_UpVector);
        } else if (IsValidGround(&info)) {
            unsigned char grounded = vehicle->grounded;

            vehicle->grounded = 1;
            vehicle->fallSpeed = 0.0f;
            result = grounded ? GROUND_NO_CHANGE : GROUND_LANDED;
            AddScaled(pos, &start, &vehicle->up, config->hoverHeight - distance);
            Copy(normal, &info.normal);
        } else if (!vehicle->grounded) {
            Copy(normal, &G_UpVector);
        } else if (Dot(&vehicle->up, &info.normal) > 0.95f) {
            Copy(normal, &info.normal);
            vehicle->unk_58 -= 20.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            if (onGround)
                *onGround = 1;
        } else if (!VehicleCollision_UpdateGroundInvalidNormalCollision__FP7VehicleP4VEC3T1PC13VehicleConfig(vehicle, pos, normal, config)) {
            Copy(normal, &G_UpVector);
            result = LeaveGround(vehicle);
        }
    } else {
        Copy(normal, &G_UpVector);
        result = LeaveGround(vehicle);
        if (hit) {
            vehicle->airFrames = 0;
        } else if (vehicle->fallSpeed < 0.0f) {
            vehicle->airFrames++;
            if (vehicle->airFrames > 75) {
                unsigned char hasFloor = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&floorHeight, &floorInfo, &start, start.y - D_L08_0024E844, 0x38, 0);

                if (!hasFloor)
                    result = GROUND_LOST;
            }
        }
    }
    return result;
}
