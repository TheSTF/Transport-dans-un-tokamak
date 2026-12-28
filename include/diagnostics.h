#ifndef TOKAMAK_DIAGNOSTICS_H
#define TOKAMAK_DIAGNOSTICS_H

#include "params.h"
#include "grid.h"

/* definition de la structure Diag : qui contient tous les diagnostics du tokamak */

typedef struct {
    double W;      /* energie totale sur le masque [J] */
    double W_th;   /* energie thermique au-dessus de T_edge [J] */
    double P_ohm;  /* puissance ohmique [W] */
    double P_nbi;  /* puissance NBI [W] */
    double P_loss; /* pertes diffusives au bord [W] */
    double tau_E;  /* temps de confinement W_th / P_loss [s] */
    double H98;    /* facteur H98 [-] */
    double f_GW;   /* fraction de Greenwald [-] */
    double beta_N; /* beta normalise [%] */
    double q95;    /* facteur de securite a 95 % [-] */
    double nTtau;  /* triple produit n * T0 * tau_E [keV s m^-3] */
    double P_LH;   /* seuil L-H de Martin [W] */
} Diag;

/* Conversions d'unites */
double kev_to_joule(double T_keV);
double joule_to_kev(double T_J);

/* Diagnostics 0D (S1) -- retournent NAN hors du domaine physique (NaN/Inf inclus).
 * Note : p_lh_martin implemente l'Eq. (2) de Martin et al. (2008) calibree en
 * deuterium pur (M = 2) ; en melange D-T, prevoir un facteur ~ 2 / M. */

double plasma_volume(const Params *p);               /* [m^3]  */
double greenwald_density(const Params *p);           /* [m^-3] */
double beta_max_troyon(const Params *p);             /* [%]    */
double q95_estimate(const Params *p);                /* [-]    */
double tau_ipb98(const Params *p, double P_loss_W);  /* [s]    */
double p_lh_martin(const Params *p);                 /* [W]    */

/* Note : diag_compute sera expose ici lors de son implementation au jalon S3. */

#endif /* TOKAMAK_DIAGNOSTICS_H */
