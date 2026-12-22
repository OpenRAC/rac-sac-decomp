/* GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff -- 192 bytes. LEVEL24.REL:0x0CA780 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x0CA790 (192 bytes linked)
 *
 * Ported from src/levels/15_giant_clank_metalis/LEVEL_15_104B30.c; the two
 * bodies are identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

typedef struct Position {
    float x, y, z;
} Position;

typedef struct EffectElement {
    Position position;
    unsigned char reserved[0x24];
} EffectElement;

typedef struct EffectTargets {
    unsigned char reserved[0x60];
    Position positions[8];
} EffectTargets;

typedef struct Obj {
    unsigned char reserved00[0x278];
    EffectElement elements[8];
    unsigned char reserved3F8[0x38];
    EffectTargets *targets;
} Obj;

extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(Position *element, Position *target, float start, float end);
extern void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(void *element);

void GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(Obj *object, int mask, float start, float end)
{
    EffectElement *p;
    EffectElement *q;
    int i;

    p = object->elements;
    q = p;
    for (i = 0; i < 8; q++, i++, p++) {
        if (((mask >> i) & 1) != 0) {
            GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(&q->position, &object->targets->positions[i], start, end);
        } else {
            GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(&p->position);
        }
    }
}
