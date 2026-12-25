/* func_0013F228 -- 1928 bytes.
 *
 * Works out how a channel is heard from its place in the world, given the time
 * since the last update in milliseconds. For every voice that is not marked as
 * flat and for every listener it finds the distance, and for the nearest
 * listener the volume (from the callback of the system, from a curve of points,
 * or by a linear or an inverse law between the smallest and largest distance)
 * and the effect of the sound cone. With only one listener it also finds the
 * change of pitch caused by the two velocities. Stores the volume, the pitch
 * factor and the cone factor; returns the first error met, otherwise 0.
 */

typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    float distance;
    float volume;
    float unk_08;
} CurvePoint;

typedef struct {
    Vector position;            /* 0x00 */
    char pad_0C[0xC];
    Vector velocity;            /* 0x18 */
    char pad_24[0x48];
    int moved;                  /* 0x6C */
} Listener;

typedef struct {
    char pad_000[0x1C];
    int flags;                  /* 0x01C */
    char pad_020[0x6E8];
    float (*rolloff)(unsigned int handle, float distance); /* 0x708 */
} System;

typedef struct {
    char pad_00[0x74];
    unsigned int handle;        /* 0x74 */
} Owner;

typedef struct {
    char pad_00[0xC];
    Owner *owner;               /* 0x0C */
    char pad_10[0xC];
    int flags;                  /* 0x1C */
} Voice;

typedef struct {
    char pad_000[0x2C];
    System *system;             /* 0x02C */
    int voice_count;            /* 0x030 */
    Voice *voices[16];          /* 0x034 */
    char pad_074[0x4];
    int flags;                  /* 0x078 */
    char pad_07C[0xC4];
    float volume;               /* 0x140 */
    float pitch;                /* 0x144 */
    Vector position;            /* 0x148 */
    Vector velocity;            /* 0x154 */
    float distance;             /* 0x160 */
    float min_distance;         /* 0x164 */
    float max_distance;         /* 0x168 */
    float cone;                 /* 0x16C */
    float cone_inside;          /* 0x170 */
    float cone_outside;         /* 0x174 */
    float cone_volume;          /* 0x178 */
    Vector cone_direction;      /* 0x17C */
    char pad_188[0x18];
    CurvePoint *curve;          /* 0x1A0 */
    int curve_count;            /* 0x1A4 */
    char pad_1A8[0x8];
    float doppler_level;        /* 0x1B0 */
} Channel;

extern int func_0015BE58(System *system, int *count);
extern int func_0015C8C0(System *system, int index, Listener **listener);
extern int func_0015BF38(System *system, float *doppler, float *distance, float *rolloff);
extern float func_0017AC18(float value);   /* arc cosine */
extern float func_0017B708(float value);   /* square root */
#define sqrtf func_0017B708

static __inline__ float Clamp(float d) { if (d < -1.0f) d = -1.0f; else if (d > 1.0f) d = 1.0f; return d; }
int func_0013F228(Channel *self, int elapsed)
{
    float pitch = 1.0f;
    float volume = 1.0f;
    float cone = 1.0f;
    int i, j;

    for (i = 0; i < self->voice_count; i++) {
        int listeners;
        float closest;
        int result;

        if (self->voices[i]->flags & 8)
            continue;
        result = func_0015BE58(self->system, &listeners);
        if (result)
            return result;
        closest = 1000000000.0f;

        for (j = 0; j < listeners; j++) {
            Listener *listener;
            float doppler_scale, distance_factor, rolloff_scale;
            Vector direction;
            float distance;

            result = func_0015C8C0(self->system, j, &listener);
            if (result)
                return result;
            if (!(self->flags & 0x10) && !listener->moved)
                return 0;
            result = func_0015BF38(self->system, &doppler_scale, &distance_factor, &rolloff_scale);
            if (result)
                return result;
            doppler_scale *= self->doppler_level;

            if (self->voices[i]->flags & 0x40000) {
                direction = self->position;
            } else {
                direction.x = self->position.x - listener->position.x;
                direction.y = self->position.y - listener->position.y;
                direction.z = self->position.z - listener->position.z;
            }
            if (self->system->flags & 2)
                direction.z = -direction.z;
            distance = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
            distance = __builtin_sqrtf(distance);

            if (distance < closest) {
                closest = distance;
                self->distance = distance;
                if (self->system->rolloff) {
                    volume = self->system->rolloff(self->voices[i]->owner->handle, distance);
                } else if (self->voices[i]->flags & 0x4000000) {
                    if (self->curve && self->curve_count) {
                        if (self->curve[self->curve_count - 1].distance <= distance) {
                            volume = self->curve[self->curve_count - 1].volume;
                        } else {
                            int k;

                            for (k = 1; k < self->curve_count; k++) {
                                if (self->curve[k - 1].distance <= distance && distance < self->curve[k].distance) {
                                    float t = (distance - self->curve[k - 1].distance)
                                              / (self->curve[k].distance - self->curve[k - 1].distance);

                                    volume = (1.0f - t) * self->curve[k - 1].volume + t * self->curve[k].volume;
                                    break;
                                }
                            }
                        }
                    } else {
                        volume = 1.0f;
                    }
                } else {
                    if (distance >= self->max_distance)
                        distance = self->max_distance;
                    if (distance < self->min_distance)
                        distance = self->min_distance;
                    if (self->voices[i]->flags & 0x200000) {
                        float range = self->max_distance - self->min_distance;

                        if (range <= 0.0f)
                            volume = 1.0f;
                        else {
                            distance = self->max_distance - distance;
                            volume = distance / range;
                        }
                    } else {
                        if (distance > self->min_distance && rolloff_scale != 1.0f) {
                            distance -= self->min_distance;
                            distance *= rolloff_scale;
                            distance += self->min_distance;
                        }
                        if (distance < 0.000001f)
                            distance = 0.000001f;
                        volume = self->min_distance / distance;
                    }
                }
                if (volume < 0.0f)
                    volume = 0.0f;
                if (volume > 1.0f)
                    volume = 1.0f;

                if (self->cone_outside < 360.0f || self->cone_inside < 360.0f) {
                    float angle;

                    if (self->distance <= 0.0f) {
                        angle = 0.0f;
                    } else {
                        float dot;
                        float scale = 1.0f / self->distance;
                        Vector facing = self->cone_direction;

                        if (self->system->flags & 2)
                            facing.z = -facing.z;
                        direction.x *= scale;
                        direction.y *= scale;
                        direction.z *= scale;
                        angle = -(direction.x * facing.x + direction.y * facing.y + direction.z * facing.z);
                        if (angle < -1.0f)
                            dot = -1.0f;
                        else if (angle > 1.0f)
                            dot = 1.0f;
                        else
                            dot = angle;
                        angle = func_0017AC18(dot) / 3.14159265f * 180.0f;
                        angle *= 2.0f;
                    }
                    if (angle < self->cone_inside) {
                        cone = 1.0f;
                    } else if (angle < self->cone_outside) {
                        float t = (angle - self->cone_inside) / (self->cone_outside - self->cone_inside);

                        cone = self->cone_volume * t + (1.0f - t);
                    } else {
                        cone = self->cone_volume;
                    }
                }
            }

            if (doppler_scale > 0.0f && listeners == 1) {
                float seconds;
                Vector relative;
                Vector previous;
                Vector move;
                float last;

                if (elapsed > 0 && elapsed <= 1000)
                    seconds = (float)elapsed / 1000.0f;
                else
                    seconds = 1.0f;
                move.x = self->velocity.x * seconds;
                move.y = self->velocity.y * seconds;
                move.z = self->velocity.z * seconds;
                previous.x = self->position.x - move.x;
                previous.y = self->position.y - move.y;
                previous.z = self->position.z - move.z;
                if (self->voices[i]->flags & 0x40000) {
                    relative = previous;
                } else {
                    Vector place;

                    move.x = listener->velocity.x * seconds;
                    move.y = listener->velocity.y * seconds;
                    move.z = listener->velocity.z * seconds;
                    place.x = listener->position.x - move.x;
                    place.y = listener->position.y - move.y;
                    place.z = listener->position.z - move.z;
                    relative.x = previous.x - place.x;
                    relative.y = previous.y - place.y;
                    relative.z = previous.z - place.z;
                }
                last = relative.x * relative.x + relative.y * relative.y + relative.z * relative.z;
                last = __builtin_sqrtf(last);
                pitch = distance_factor * 340.0f;
                pitch -= (self->distance - last) / seconds * doppler_scale;
                pitch /= distance_factor * 340.0f;
            }
            if (pitch < 0.000001f)
                pitch = 0.000001f;
        }
    }
    self->volume = volume;
    self->cone = cone;
    self->pitch = pitch;
    return 0;
}
