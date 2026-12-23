/* BOLTCRANK_GetDirection__FP7RATCHET -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the signed angle between the stick and the player's right side while a
 * bolt crank is turned, or zero when the stick is idle or outside the useful
 * range. Also runs the timer that keeps the turning button held.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct Stick {
    VEC4 direction;  /* 0x00 */
    float magnitude; /* 0x10 */
} Stick;

typedef struct RATCHET {
    char pad_0[0x80];
    Stick stick;          /* 0x080 */
    char pad_94[0x64];
    VEC3 forward;         /* 0x0F8 */
    char pad_104[0x9B6];
    unsigned short substate; /* 0xABA */
    char pad_ABC[0xAC];
    unsigned int circleHoldTime; /* 0xB68 */
} RATCHET;

extern const VEC3 G_UpVector;
extern int g_boltcrank_circle_hold_time;
extern float sqrtf(float x);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v) {
    float lengthSq = Dot(v, v);
    float scale;

    if (!(lengthSq < 9.53674316e-07f)) {
        scale = 1.0f / sqrtf(lengthSq);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

float BOLTCRANK_GetDirection__FP7RATCHET(RATCHET *self) {
    Stick *stick = &self->stick;
    VEC4 direction;
    VEC3 right;
    float angle;

    if (self->circleHoldTime > 0) {
        self->circleHoldTime--;
        if (self->circleHoldTime <= 0) {
            self->circleHoldTime = 0;
        }
    }
    if (self->substate == 4) {
        self->circleHoldTime = g_boltcrank_circle_hold_time;
    }

    direction = stick->direction;
    if (stick->magnitude < 0.1f) {
        return 0.0f;
    }

    Cross(&right, &self->forward, &G_UpVector);
    Normalize(&right);
    angle = VEC_AngleBetweenVectors__FPC4VEC3T0b((VEC3 *)&direction, &right, 1);
    if (Dot(&self->forward, (VEC3 *)&direction) < 0.0f) {
        angle = -angle;
    }
    if (angle < 0.0872664675f || angle > 2.3561945f) {
        return 0.0f;
    }
    self->circleHoldTime = g_boltcrank_circle_hold_time;
    return angle;
}
