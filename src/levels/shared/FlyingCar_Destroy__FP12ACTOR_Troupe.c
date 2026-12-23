/* FlyingCar_Destroy__FP12ACTOR_Troupe -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the sound of every car in every block of the troupe.
 */

typedef struct CarSound CarSound;

typedef struct CarSoundVtbl {
    char pad_00[0x10];
    short releaseDelta;             /* 0x10 */
    short releaseIndex;
    void (*release)(void *self);    /* 0x14 */
} CarSoundVtbl;

struct CarSound {
    char pad_00[0xC];
    CarSoundVtbl *vtbl;             /* 0x0C */
};

typedef struct FlyingCar_Actor {
    struct FlyingCar_Actor *next;   /* 0x00 */
    char pad_04[0x90];
    CarSound *sound;                /* 0x94 */
} FlyingCar_Actor;

typedef struct FlyingCar_ActorList {
    FlyingCar_Actor *first;         /* 0x00 */
} FlyingCar_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    FlyingCar_ActorList *actors;    /* 0x0C */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
} ACTOR_Troupe;

void FlyingCar_Destroy__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ACTOR_Block *block;
    FlyingCar_Actor *car;
    FlyingCar_Actor *next;

    for (block = troupe->blocks; block != 0; block = block->next) {
        for (car = block->actors->first; car != 0; car = next) {
            next = car->next;
            if (car->sound != 0) {
                car->sound->vtbl->release((char *)car->sound + car->sound->vtbl->releaseDelta);
                car->sound = 0;
            }
        }
    }
}
