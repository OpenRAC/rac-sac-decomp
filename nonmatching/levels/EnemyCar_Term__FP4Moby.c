/* EnemyCar_Term__FP4Moby -- 160 bytes. LEVEL26.REL 0x0C0930 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 7 of 40 words differ.
 * Everything matches until the virtual calls: the compiled code keeps the
 * class table pointer in one temporary and the second hook's function
 * pointer in another, whereas retail uses a different pair, with a third
 * register for the second function pointer. Mismatch class: register
 * allocation of call temporaries.
 *
 * Terminates an enemy car: walks the list of attached sub-objects, calling
 * two virtual teardown hooks on each (adjusting the this pointer by
 * per-class offsets), then terminates the vehicle base and stops the car's
 * sound crossfader.
 *
 * Reopen by reading the second hook's function pointer into its own local
 * immediately before its call, and by reading the class pointer from the
 * sub-object separately before each hook, as retail does. A single
 * class-table load shared by both hooks would drop a load that retail
 * keeps.
 */
struct Moby;
struct SoundCrossfader;
struct SoundCrossfaderConfig;

extern void VehicleEnemy_Term__FP4Moby(struct Moby *moby);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(struct SoundCrossfader *fader,
                                                                              const struct SoundCrossfaderConfig *config);
extern char D_L26_002039D0[];

typedef struct SubVtbl {
    char pad_00[0x10];
    short adjust_10;                    /* 0x10 */
    char pad_12[2];
    void (*fn_14)(void *self, struct Moby *moby);   /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust_20;                    /* 0x20 */
    char pad_22[2];
    void (*fn_24)(void *self, struct Moby *moby);   /* 0x24 */
} SubVtbl;

typedef struct SubObj {
    char pad_00[8];
    SubVtbl *vtbl;                      /* 0x08 */
} SubObj;

typedef struct EnemyCar {
    char pad_00[0x12C];
    SubObj *sub_12C;                    /* 0x12C */
    char pad_130[1];                    /* 0x130: sound crossfader */
} EnemyCar;

struct Moby {
    char pad_00[0x58];
    EnemyCar *car;                      /* 0x58 */
};

void EnemyCar_Term__FP4Moby(struct Moby *moby)
{
    EnemyCar *car;
    SubObj **slot;
    SubObj *sub;
    SubVtbl *vtbl;

    car = moby->car;
    slot = &car->sub_12C;
    if (*slot != 0) {
        do {
            sub = *slot;
            vtbl = sub->vtbl;
            vtbl->fn_24((char *)sub + vtbl->adjust_20, moby);
            vtbl = sub->vtbl;
            vtbl->fn_14((char *)sub + vtbl->adjust_10, moby);
        } while (*slot != 0);
    }
    VehicleEnemy_Term__FP4Moby(moby);
    SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig((struct SoundCrossfader *)&car->pad_130,
                                                                      (const struct SoundCrossfaderConfig *)D_L26_002039D0);
}
