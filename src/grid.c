#include "grid.h"
#include "constants.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

int grid_init(Grid *g, const Params *p, int nr, int nz) {
    if (!g || !p || nr < 2 || nz < 2) {
        return -1;
    }
    if (!isfinite(p->R0) || !isfinite(p->a) || !isfinite(p->kappa) ||
        p->a <= 0.0 || p->kappa <= 0.0 || p->R0 <= 1.2 * p->a) {
        return -1;
    }

    double r_max = p->R0 + 1.2 * p->a;
    double z_max = 1.2 * p->kappa * p->a;

    g->nr    = nr;
    g->nz    = nz;
    g->r_min = p->R0 - 1.2 * p->a;
    g->z_min = -z_max;
    g->dr    = (r_max - g->r_min) / (double)(nr - 1);
    g->dz    = (2.0 * z_max)      / (double)(nz - 1);
    return 0;
}

double grid_r(const Grid *g, int i) { return g->r_min + (double)i * g->dr; }
double grid_z(const Grid *g, int j) { return g->z_min + (double)j * g->dz; }

int field_alloc(Field *f, const Grid *g) {
    if (!f) {
        return -1;
    }
    f->g = NULL;
    f->v = NULL;

    if (!g || g->nr < 2 || g->nz < 2) {
        return -1;
    }

    size_t nr = (size_t)g->nr;
    size_t nz = (size_t)g->nz;
    if (nr > SIZE_MAX / nz) {
        return -1;
    }
    size_t count = nr * nz;
    if (count > SIZE_MAX / sizeof(double)) {
        return -1;
    }

    f->v = calloc(count, sizeof(double));
    if (!f->v) {
        return -1;
    }
    f->g = g;
    return 0;
}

void field_free(Field *f) {
    if (!f) {
        return;
    }
    free(f->v);
    f->v = NULL;
    f->g = NULL;
}

void mask_build(unsigned char *mask, const Grid *g, const Params *p) {
    if (!mask || !g || !p || g->nr < 2 || g->nz < 2 ||
        p->a <= 0.0 || p->kappa <= 0.0) {
        return;
    }

    double inv_a2  = 1.0 / (p->a * p->a);
    double inv_ka2 = 1.0 / (p->kappa * p->a * p->kappa * p->a);
    size_t nr      = (size_t)g->nr;

    for (int j = 0; j < g->nz; ++j) {
        double Z = grid_z(g, j);
        size_t row = (size_t)j * nr;
        for (int i = 0; i < g->nr; ++i) {
            double R    = grid_r(g, i);
            double dR   = R - p->R0;
            double rho2 = dR * dR * inv_a2 + Z * Z * inv_ka2;
            mask[(size_t)i + row] = (rho2 <= 1.0) ? 1u : 0u;
        }
    }
}

double mask_volume(const unsigned char *mask, const Grid *g) {
    if (!mask || !g || g->nr < 2 || g->nz < 2) {
        return 0.0;
    }

    double vol       = 0.0;
    double cell_area = g->dr * g->dz;
    size_t nr        = (size_t)g->nr;

    for (int j = 0; j < g->nz; ++j) {
        size_t row = (size_t)j * nr;
        for (int i = 0; i < g->nr; ++i) {
            if (mask[(size_t)i + row]) {
                vol += 2.0 * PHYS_PI * grid_r(g, i) * cell_area;
            }
        }
    }
    return vol;
}