/* Lvl07VaultDoor_Update__FP4Mobyf -- 968 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the vault door while its switch, the player or nearby enemies ask for it
 * and closes it otherwise, sliding and rolling the door and its attached moby.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];
    VEC4 pos;
} MATRIX4;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;         /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                          /* 0x0E */
    unsigned char grid;                          /* 0x0F */
    Moby *owner;                                 /* 0x10 */
    struct WorldGridTransientLink **previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    WorldGridTransientLink link;     /* 0x00 */
    MATRIX4 closedMatrix;            /* 0x18 */
    VEC3 slideDir;                   /* 0x58 */
    float distance;                  /* 0x64 */
    float speed;                     /* 0x68 */
    float handleAngle;               /* 0x6C */
    int sound;                       /* 0x70 */
} VaultDoorState;

typedef struct Trigger Trigger;

typedef struct {
    Trigger *trigger;                /* 0x00 */
    Moby *attached;                  /* 0x04 */
    char pad_08[8];
    Moby *control;                   /* 0x10 */
} VaultDoorParams;

struct Moby {
    MATRIX4 matrix;                  /* 0x00 */
    char pad_40[5];
    unsigned char mode;              /* 0x45 */
    char pad_46[0xE];
    VaultDoorParams *params;         /* 0x54 */
    VaultDoorState *state;           /* 0x58 */
};

enum { DOOR_CLOSED, DOOR_OPENING, DOOR_OPEN, DOOR_CLOSING };

#define DOOR_MAX_SPEED (3.14159274f * (1.0f / 25.0f))
#define DOOR_OPEN_DISTANCE 3.7f

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                        /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int Lvl07VaultDoor_EnemiesInActiveArea__FP4Moby(Moby *self);
extern int Lvl07VaultDoor_CanPlayerOpenDoor__FP4Moby(Moby *self);
extern void Lvl07VaultDoor_RotateHandles__FP4Mobyb(Moby *self, int locking);
extern void Lvl07VaultDoor_RollDoor__FP4Mobyf(Moby *self, float angle);
extern void Lvl07VaultDoor_Moved__FP4Moby(Moby *self);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ VEC3 *GetPosition(Moby *moby)
{
    return (VEC3 *)&moby->matrix.pos;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void SubScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x - b->x * t;
    out->y = a->y - b->y * t;
    out->z = a->z - b->z * t;
}

void Lvl07VaultDoor_Update__FP4Mobyf(Moby *self, float dt)
{
    VaultDoorParams *p = self->params;
    VaultDoorState *s = self->state;

    if (p->control != 0) {
        if (p->control->mode == DOOR_OPEN) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(p->trigger, &g_pActivePlayer->pos) ||
                Lvl07VaultDoor_EnemiesInActiveArea__FP4Moby(self)) {
                if (self->mode != DOOR_OPEN) {
                    self->mode = DOOR_OPENING;
                }
            }
        } else if (self->mode != DOOR_CLOSED) {
            self->mode = DOOR_CLOSING;
        }
    } else {
        if (Lvl07VaultDoor_CanPlayerOpenDoor__FP4Moby(self) || Lvl07VaultDoor_EnemiesInActiveArea__FP4Moby(self)) {
            if (self->mode != DOOR_OPEN) {
                self->mode = DOOR_OPENING;
            }
        } else if (self->mode != DOOR_CLOSED) {
            self->mode = DOOR_CLOSING;
        }
    }

    if (self->mode == DOOR_CLOSING || self->mode == DOOR_OPENING) {
        Lvl07VaultDoor_RotateHandles__FP4Mobyb(self, 0);
        if (s->speed < DOOR_MAX_SPEED) {
            s->speed += 0.01f;
            if (s->speed > DOOR_MAX_SPEED) {
                s->speed = DOOR_MAX_SPEED;
            }
        }
        if (self->mode == DOOR_CLOSING) {
            s->distance -= s->speed;
            if (s->distance <= 0.0f) {
                self->mode = DOOR_CLOSED;
                s->distance = 0.0f;
                s->speed = 0.0f;
                CopyMatrix(&self->matrix, &s->closedMatrix);
            } else {
                SubScaled(GetPosition(self), GetPosition(self), &s->slideDir, s->speed);
            }
            Lvl07VaultDoor_RollDoor__FP4Mobyf(self, s->speed);
        } else {
            s->distance += s->speed;
            if (s->distance >= DOOR_OPEN_DISTANCE) {
                self->mode = DOOR_OPEN;
                s->distance = DOOR_OPEN_DISTANCE;
                s->speed = 0.0f;
                AddScaled(GetPosition(self), (const VEC3 *)&s->closedMatrix.pos, &s->slideDir, DOOR_OPEN_DISTANCE);
            } else {
                AddScaled(GetPosition(self), GetPosition(self), &s->slideDir, s->speed);
            }
            Lvl07VaultDoor_RollDoor__FP4Mobyf(self, -s->speed);
        }
        CopyVec3(GetPosition(p->attached), GetPosition(self));
        Lvl07VaultDoor_Moved__FP4Moby(self);
    } else {
        if (self->mode == DOOR_CLOSED && s->handleAngle > 0.0f) {
            Lvl07VaultDoor_RotateHandles__FP4Mobyb(self, 1);
        }
        if (s->sound != G_invalidSoundHandle) {
            MOBY_StopSound__FUi(s->sound);
            s->sound = G_invalidSoundHandle;
        }
    }
}
