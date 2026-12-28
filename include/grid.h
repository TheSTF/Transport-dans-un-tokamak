#ifndef TOKAMAK_GRID_H
#define TOKAMAK_GRID_H

#include "params.h"

/* definition des structures */

typedef struct {
    int nr;
    int nz;
    double r_min;
    double z_min;
    double dr;
    double dz;
} Grid;

typedef struct {
    const Grid *g;
    double *v; /* stockage linearise : v[i + nr * j], i rapide */
} Field;


/* prototypes et fonctions : qui permettent de manipuler la grille */
int    grid_init(Grid *g, const Params *p, int nr, int nz);

double grid_r(const Grid *g, int i);
double grid_z(const Grid *g, int j);

/* prototypes et fonctions : qui permettent de manipuler les champs */
int    field_alloc(Field *f, const Grid *g);
void   field_free(Field *f);

/* prototypes et fonctions : qui permettent de manipuler les masques */
/* Construit le masque elliptique (1 dans le plasma, 0 hors du masque).
 * mask_volume integre 2*pi*R*dR*dZ sur les noeuds actifs (supposes strictement
 * interieurs au rectangle [R_min, R_max] x [Z_min, Z_max]). */
int    mask_build(unsigned char *mask, const Grid *g, const Params *p);
double mask_volume(const unsigned char *mask, const Grid *g);

#endif /* TOKAMAK_GRID_H */