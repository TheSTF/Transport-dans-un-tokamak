#include "params.h"
#include <math.h>
#include <stdio.h>

Params params_machine(void) {
    Params p = {0};

    p.R0        = 1.0;       /* [m] */
    p.a         = 0.4;       /* [m] */
    p.kappa     = 1.7;       /* [-] */
    p.delta     = 0.0;       /* [-] */
    p.B0        = 5.0;       /* [T] */
    p.Ip        = 1.0e6;     /* [A] */
    p.n         = 5.0e19;    /* [m^-3] */
    p.M         = 2.0;       /* deuterium pur [uma] */
    p.Zeff      = 1.0;       /* aucune impurete [-] */
    p.chi       = 1.0;       /* valeur nominale avant calibration [m^2/s] */
    p.T_edge    = 0.1;       /* [keV] */
    p.P_nbi_nom = 10.0e6;    /* [W] */
    p.sigma_nbi = p.a / 3.0; /* [m] */

    return p;
}

Params params_iter(void) {
    Params p = {0};

    /* Parametres ITER-FEAT (Q = 10).
     * Note : kappa = 1.70 est la valeur a 95 % du flux (pour q95) ;
     * la loi IPB98(y,2) utilise kappa_a = S_perp / (pi * a^2) = 1.743. */
    p.R0        = 6.2;       /* [m] */
    p.a         = 2.0;       /* [m] */
    p.kappa     = 1.70;      /* kappa_95 [-] (separatrice : 1.85) */
    p.delta     = 0.33;      /* delta_95 [-] (separatrice : 0.49) */
    p.B0        = 5.3;       /* [T] */
    p.Ip        = 15.0e6;    /* [A] */
    p.n         = 1.014e20;  /* [m^-3] (f_GW = 0.85) */
    p.M         = 2.5;       /* melange D-T 50/50 [uma] */
    p.Zeff      = 1.7;       /* scenario inductif ITER [-] */
    p.chi       = 1.0;       /* valeur nominale [m^2/s] */
    p.T_edge    = 0.1;       /* [keV] */
    p.P_nbi_nom = 33.0e6;    /* NBI nominal ITER (50 MW ext. totaux) [W] */
    p.sigma_nbi = p.a / 3.0; /* [m] */

    return p;
}

int params_validate(const Params *p) {
    if (!p) {
        return -1;
    }
    if (!isfinite(p->R0) || !isfinite(p->a) || !isfinite(p->kappa) ||
        !isfinite(p->delta) || !isfinite(p->B0) || !isfinite(p->Ip) ||
        !isfinite(p->n) || !isfinite(p->M) || !isfinite(p->Zeff) ||
        !isfinite(p->chi) || !isfinite(p->T_edge) ||
        !isfinite(p->P_nbi_nom) || !isfinite(p->sigma_nbi)) {
        return -1;
    }
    /* R0 > 1.2 * a garantit R_min = R0 - 1.2 * a > 0 (pas de singularite en 1/R) */
    if (p->a <= 0.0 || p->R0 <= 1.2 * p->a) {
        return -1;
    }
    if (p->kappa <= 0.0 || fabs(p->delta) >= 1.0) {
        return -1;
    }
    if (p->B0 <= 0.0 || p->Ip <= 0.0 || p->n <= 0.0 || p->M <= 0.0) {
        return -1;
    }
    /* T_edge > 0 evite la divergence de la resistivite de Spitzer en T^(-3/2) */
    if (p->Zeff < 1.0 || p->chi <= 0.0 || p->T_edge <= 0.0) {
        return -1;
    }
    if (p->P_nbi_nom < 0.0 || p->sigma_nbi <= 0.0) {
        return -1;
    }
    return 0;
}

void params_print(const Params *p) {
    if (!p) {
        return;
    }
    printf("R0        = %g m\n",      p->R0);
    printf("a         = %g m\n",      p->a);
    printf("kappa     = %g\n",        p->kappa);
    printf("delta     = %g\n",        p->delta);
    printf("B0        = %g T\n",      p->B0);
    printf("Ip        = %g A\n",      p->Ip);
    printf("n         = %g m^-3\n",   p->n);
    printf("M         = %g uma\n",    p->M);
    printf("Zeff      = %g\n",        p->Zeff);
    printf("chi       = %g m^2/s\n",  p->chi);
    printf("T_edge    = %g keV\n",    p->T_edge);
    printf("P_nbi     = %g W\n",      p->P_nbi_nom);
    printf("sigma_nbi = %g m\n",      p->sigma_nbi);
}