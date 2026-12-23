/* COL_FindFirstIntersectingTri__FRC11LineSegmentPf -- 2804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips the segment to the bounds of the active collision mesh, then walks
 * the mesh grid cell by cell along it and returns the index of the nearest
 * triangle hit, or -1. The hit fraction is stored through the second argument.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 start; /* 0x00 */
    VEC3 end;   /* 0x0C */
    VEC3 dir;   /* 0x18 */
} LineSegment;

typedef struct {
    char pad_0[0x4C];
} ColFileTriangle;

typedef struct {
    char pad_0[0xC];
    ColFileTriangle *tris;              /* 0x0C */
    unsigned short *counts; /* 0x10 */
    unsigned short **lists; /* 0x14 */
    char pad_18[8];
    int nx;                 /* 0x20 */
    int ny;                 /* 0x24 */
    int nz;                 /* 0x28 */
    VEC3 cell;              /* 0x2C */
    VEC3 min;               /* 0x38 */
    VEC3 max;               /* 0x44 */
} CollisionMesh;

extern CollisionMesh *D_L01_0027DEAC;
extern float D_L01_002BA894;

extern int func_L01_18C570(VEC3 *point);
extern int COL_CheckTriLineSegClsn__FRC15ColFileTriangleRC11LineSegmentPf(ColFileTriangle *tri, LineSegment *seg, float *out);

static __inline__ float *Axis(VEC3 *v, int axis)
{
    return &v->x + axis;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int GridCell(float *pos, float *min, float *size, int *count)
{
    int cell = (int)((*pos - *min) / *size);
    int last = *count - 1;

    return *Min(&cell, &last);
}

int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(LineSegment *seg, float *out)
{
    VEC3 inv;
    VEC3 a;
    VEC3 b;
    VEC3 pos;
    VEC3 tmax;
    VEC3 dt;
    int codeA;
    int codeB;
    int cx, cy, cz;
    int ex, ey, ez;
    int stepX, stepY, stepZ;
    int mask;
    int hit;
    float best;
    float t;

    a = seg->start;
    b = seg->end;
    codeA = func_L01_18C570(&seg->start);
    codeB = func_L01_18C570(&seg->end);
    inv.x = seg->dir.x != 0.0f ? 1.0f / seg->dir.x : 0.0f;
    inv.y = seg->dir.y != 0.0f ? 1.0f / seg->dir.y : 0.0f;
    inv.z = seg->dir.z != 0.0f ? 1.0f / seg->dir.z : 0.0f;

    while (codeA | codeB) {
        VEC3 *p;
        int *code;

        if (codeA & codeB) {
            return -1;
        }
        if (codeA) {
            p = &a;
            code = &codeA;
        } else {
            p = &b;
            code = &codeB;
        }
        if (*code & 1) {
            t = (*Axis(&D_L01_0027DEAC->min, 0) - seg->start.x) * inv.x;
            *Axis(p, 0) = *Axis(&D_L01_0027DEAC->min, 0);
            *Axis(p, 1) = seg->start.y + seg->dir.y * t;
            *Axis(p, 2) = seg->start.z + seg->dir.z * t;
        } else if (*code & 2) {
            t = (*Axis(&D_L01_0027DEAC->min, 1) - seg->start.y) * inv.y;
            *Axis(p, 0) = seg->start.x + seg->dir.x * t;
            *Axis(p, 1) = *Axis(&D_L01_0027DEAC->min, 1);
            *Axis(p, 2) = seg->start.z + seg->dir.z * t;
        } else if (*code & 4) {
            t = (*Axis(&D_L01_0027DEAC->min, 2) - seg->start.z) * inv.z;
            *Axis(p, 0) = seg->start.x + seg->dir.x * t;
            *Axis(p, 1) = seg->start.y + seg->dir.y * t;
            *Axis(p, 2) = *Axis(&D_L01_0027DEAC->min, 2);
        } else if (*code & 8) {
            t = (*Axis(&D_L01_0027DEAC->max, 0) - seg->start.x) * inv.x;
            *Axis(p, 0) = *Axis(&D_L01_0027DEAC->max, 0);
            *Axis(p, 1) = seg->start.y + seg->dir.y * t;
            *Axis(p, 2) = seg->start.z + seg->dir.z * t;
        } else if (*code & 0x10) {
            t = (*Axis(&D_L01_0027DEAC->max, 1) - seg->start.y) * inv.y;
            *Axis(p, 0) = seg->start.x + seg->dir.x * t;
            *Axis(p, 1) = *Axis(&D_L01_0027DEAC->max, 1);
            *Axis(p, 2) = seg->start.z + seg->dir.z * t;
        } else {
            t = (*Axis(&D_L01_0027DEAC->max, 2) - seg->start.z) * inv.z;
            *Axis(p, 0) = seg->start.x + seg->dir.x * t;
            *Axis(p, 1) = seg->start.y + seg->dir.y * t;
            *Axis(p, 2) = *Axis(&D_L01_0027DEAC->max, 2);
        }
        *code = func_L01_18C570(p);
    }

    cx = GridCell(&a.x, &D_L01_0027DEAC->min.x, &D_L01_0027DEAC->cell.x, &D_L01_0027DEAC->nx);
    cy = GridCell(&a.y, &D_L01_0027DEAC->min.y, &D_L01_0027DEAC->cell.y, &D_L01_0027DEAC->ny);
    cz = GridCell(&a.z, &D_L01_0027DEAC->min.z, &D_L01_0027DEAC->cell.z, &D_L01_0027DEAC->nz);
    ex = GridCell(&b.x, &D_L01_0027DEAC->min.x, &D_L01_0027DEAC->cell.x, &D_L01_0027DEAC->nx);
    ey = GridCell(&b.y, &D_L01_0027DEAC->min.y, &D_L01_0027DEAC->cell.y, &D_L01_0027DEAC->ny);
    ez = GridCell(&b.z, &D_L01_0027DEAC->min.z, &D_L01_0027DEAC->cell.z, &D_L01_0027DEAC->nz);

    stepX = 0;
    stepY = 0;
    stepZ = 0;
    if (cx == ex && cy == ey && cz == ez) {
        mask = 7;
    } else {
        mask = 0;
        pos.x = D_L01_0027DEAC->min.x + D_L01_0027DEAC->cell.x * cx;
        pos.y = D_L01_0027DEAC->min.y + D_L01_0027DEAC->cell.y * cy;
        pos.z = D_L01_0027DEAC->min.z + D_L01_0027DEAC->cell.z * cz;

        if (seg->dir.x < -0.00001f) {
            stepX = -1;
            if (cx <= ex) {
                mask |= 1;
            }
            tmax.x = (pos.x - seg->start.x) * inv.x;
            dt.x = -D_L01_0027DEAC->cell.x * inv.x;
        } else if (seg->dir.x > 0.00001f) {
            stepX = 1;
            if (cx >= ex) {
                mask |= 1;
            }
            pos.x += D_L01_0027DEAC->cell.x;
            tmax.x = (pos.x - seg->start.x) * inv.x;
            dt.x = D_L01_0027DEAC->cell.x * inv.x;
        } else {
            mask |= 1;
            tmax.x = D_L01_002BA894;
        }

        if (seg->dir.y < -0.00001f) {
            stepY = -1;
            if (cy <= ey) {
                mask |= 2;
            }
            tmax.y = (pos.y - seg->start.y) * inv.y;
            dt.y = -D_L01_0027DEAC->cell.y * inv.y;
        } else if (seg->dir.y > 0.00001f) {
            stepY = 1;
            if (cy >= ey) {
                mask |= 2;
            }
            pos.y += D_L01_0027DEAC->cell.y;
            tmax.y = (pos.y - seg->start.y) * inv.y;
            dt.y = D_L01_0027DEAC->cell.y * inv.y;
        } else {
            mask |= 2;
            tmax.y = D_L01_002BA894;
        }

        if (seg->dir.z < -0.00001f) {
            stepZ = -1;
            if (cz <= ez) {
                mask |= 4;
            }
            tmax.z = (pos.z - seg->start.z) * inv.z;
            dt.z = -D_L01_0027DEAC->cell.z * inv.z;
        } else if (seg->dir.z > 0.00001f) {
            stepZ = 1;
            if (cz >= ez) {
                mask |= 4;
            }
            pos.z += D_L01_0027DEAC->cell.z;
            tmax.z = (pos.z - seg->start.z) * inv.z;
            dt.z = D_L01_0027DEAC->cell.z * inv.z;
        } else {
            mask |= 4;
            tmax.z = D_L01_002BA894;
        }
    }

    best = D_L01_002BA894;
    hit = -1;
    while (1) {
        float exitZ;
        int index = D_L01_0027DEAC->nx * D_L01_0027DEAC->ny * cz + D_L01_0027DEAC->nx * cy + cx;
        unsigned short *tri = D_L01_0027DEAC->lists[index];
        unsigned short *end = tri + D_L01_0027DEAC->counts[index];

        for (; tri < end; tri++) {
            if (COL_CheckTriLineSegClsn__FRC15ColFileTriangleRC11LineSegmentPf(&D_L01_0027DEAC->tris[*tri], seg, &t) && t < best) {
                best = t;
                hit = *tri;
            }
        }

        if (mask == 7) {
            break;
        }
        exitZ = tmax.z;
        if (tmax.x <= tmax.y && tmax.x <= exitZ) {
            if (best <= tmax.x) {
                break;
            }
            if (stepX < 0) {
                if (cx > 0) {
                    cx--;
                    if (cx <= ex) {
                        mask |= 1;
                    }
                }
            } else if (stepX > 0) {
                if (cx < D_L01_0027DEAC->nx - 1) {
                    cx++;
                    if (cx >= ex) {
                        mask |= 1;
                    }
                }
            }
            tmax.x += dt.x;
        } else if (tmax.y <= tmax.x && tmax.y <= exitZ) {
            if (best <= tmax.y) {
                break;
            }
            if (stepY < 0) {
                if (cy > 0) {
                    cy--;
                    if (cy <= ey) {
                        mask |= 2;
                    }
                }
            } else if (stepY > 0) {
                if (cy < D_L01_0027DEAC->ny - 1) {
                    cy++;
                    if (cy >= ey) {
                        mask |= 2;
                    }
                }
            }
            tmax.y += dt.y;
        } else {
            if (best <= exitZ) {
                break;
            }
            if (stepZ < 0) {
                if (cz > 0) {
                    cz--;
                    if (cz <= ez) {
                        mask |= 4;
                    }
                }
            } else if (stepZ > 0) {
                if (cz < D_L01_0027DEAC->nz - 1) {
                    cz++;
                    if (cz >= ez) {
                        mask |= 4;
                    }
                }
            }
            tmax.z = exitZ + dt.z;
        }
    }

    if (hit >= 0 && out != 0) {
        *out = best;
    }
    return hit;
}
