#include "diagnostics.h"
#include "grid.h"
#include "io.h"
#include "params.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;

/* Rejette explicitement NaN et Inf : !(err <= tol) est vrai si err est NaN. */

static void check_rel(const char *name, double got, double ref, double tol) {
    if (!isfinite(got) || !isfinite(ref)) {
        fprintf(stderr, "[FAIL] %s: valeur non finie (got=%.6g ref=%.6g)\n",
                name, got, ref);
        failures++;
        return;
    }
    double denom = fabs(ref);
    double err   = (denom > 0.0) ? (fabs(got - ref) / denom) : fabs(got - ref);
    if (!(err <= tol)) {
        fprintf(stderr, "[FAIL] %s: got=%.8g ref=%.8g err=%.3e > %.3e\n",
                name, got, ref, err, tol);
        failures++;
    } else {
        printf("[ OK ] %s: %.6g (err=%.2e)\n", name, got, err);
    }
}
static void check_rel(const char *name, double got, double ref, double tol);


static void check_true(const char *name, int cond) {
    if (!cond) {
        fprintf(stderr, "[FAIL] %s\n", name);
        failures++;
    } else {
        printf("[ OK ] %s\n", name);
    }
}




int main(void) {
    /* 1. Conversions keV <-> J : valeur absolue CODATA + aller-retour */
    check_rel("1 keV en Joules (CODATA)", kev_to_joule(1.0), 1.602176634e-16, 1e-12);
    check_rel("keV->J->keV", joule_to_kev(kev_to_joule(12.34)), 12.34, 1e-12);

    /* 2. Validation des parametres physiques */
    Params iter = params_iter();
    Params mach = params_machine();
    check_true("params_validate(machine)", params_validate(&mach) == 0);
    check_true("params_validate(ITER)",    params_validate(&iter) == 0);
    check_true("params_validate(NULL)",    params_validate(NULL)  == -1);

    Params bad = mach;
    bad.R0 = 0.45; /* R0 <= 1.2 * a = 0.48 -> R_min <= 0 interdit */
    check_true("params_validate(R_min<=0 rejete)", params_validate(&bad) == -1);

    bad = mach;
    bad.T_edge = 0.0; /* divergence Spitzer interdite */
    check_true("params_validate(T_edge=0 rejete)", params_validate(&bad) == -1);

    bad = mach;
    bad.Zeff = 0.5; /* Zeff < 1 non physique */
    check_true("params_validate(Zeff<1 rejete)",   params_validate(&bad) == -1);

    bad = mach;
    bad.chi = NAN;
    check_true("params_validate(NaN rejete)",      params_validate(&bad) == -1);

    /* 3. Diagnostics 0D nominaux : ITER-FEAT et machine */
    check_rel("V machine",     plasma_volume(&mach),     5.369065, 1e-5);
    check_rel("V ITER (ell.)", plasma_volume(&iter),     832.205,  1e-4);
    check_rel("nG ITER",       greenwald_density(&iter), 1.19366e20, 1e-3);
    check_rel("nG machine",    greenwald_density(&mach), 1.98944e20, 1e-3);
    check_rel("beta_max ITER", beta_max_troyon(&iter),   3.96226,  5e-3);
    check_rel("beta_max mach", beta_max_troyon(&mach),   1.40,     5e-3);
    check_rel("q95 ITER",      q95_estimate(&iter),      3.00,     1e-2);
    check_rel("q95 machine",   q95_estimate(&mach),      10.0337,  1e-2);

    /* IPB98 ITER-FEAT utilise kappa_a = 1.743 et P_loss = 87 MW */
    Params iter_ipb = iter;
    iter_ipb.kappa = 1.743;
    check_rel("tau_E ITER",    tau_ipb98(&iter_ipb, 87e6), 3.68,   1e-2);
    check_rel("tau_E machine", tau_ipb98(&mach, 10e6),     0.0287, 1e-2);

    /* Seuil L-H de Martin et al. (2008) : machine et Table 1 ITER (en D, M = 2) */
    check_rel("P_LH machine",  p_lh_martin(&mach), 1.9835e6, 1e-2);
    Params iter_d = iter;
    iter_d.M = 2.0;
    iter_d.n = 0.5e20;
    check_rel("P_LH ITER n20=0.5 (Martin Tab.1 ~52 MW)", p_lh_martin(&iter_d), 52.6e6, 1.5e-2);
    iter_d.n = 1.0e20;
    check_rel("P_LH ITER n20=1.0 (Martin Tab.1 ~86 MW)", p_lh_martin(&iter_d), 86.5e6, 1.5e-2);

    /* 4. Diagnostics 0D hors domaine (0, negatifs, NaN, Inf) : doivent retourner NaN */
    check_true("tau_ipb98(P=0) -> NaN",    isnan(tau_ipb98(&mach, 0.0)));
    check_true("tau_ipb98(P<0) -> NaN",    isnan(tau_ipb98(&mach, -1.0e6)));
    check_true("tau_ipb98(P=Inf) -> NaN",  isnan(tau_ipb98(&mach, INFINITY)));
    check_true("greenwald(NULL) -> NaN",   isnan(greenwald_density(NULL)));
    bad = mach;
    bad.a = bad.R0; /* eps = 1 -> singularite torique */
    check_true("q95(eps=1) -> NaN",        isnan(q95_estimate(&bad)));
    bad = mach;
    bad.R0 = INFINITY;
    check_true("q95(R0=Inf) -> NaN",       isnan(q95_estimate(&bad)));
    bad = mach;
    bad.B0 = NAN;
    check_true("p_lh_martin(B0=NaN)->NaN", isnan(p_lh_martin(&bad)));

    /* 5. Grille, symetrie, cas degeneres et volume du masque (65^2 puis 129^2) */
    Grid g_bad;
    check_true("grid_init(nr=1) rejete",  grid_init(&g_bad, &mach, 1, 65)  == -1);
    check_true("grid_init(nr=-5) rejete", grid_init(&g_bad, &mach, -5, 65) == -1);

    g_bad.nr = -5;
    g_bad.nz = 3;
    Field f_bad;
    check_true("field_alloc(nr=-5) rejete sans overflow", field_alloc(&f_bad, &g_bad) == -1);
    field_free(NULL); /* ne doit pas planter */

    Grid g65;
    check_true("grid_init 65x65", grid_init(&g65, &mach, 65, 65) == 0);
    check_rel("R_min", grid_r(&g65, 0),  0.52,  1e-12);
    check_rel("R_mid", grid_r(&g65, 32), 1.00,  1e-12);
    check_rel("R_max", grid_r(&g65, 64), 1.48,  1e-12);
    check_rel("Z_min", grid_z(&g65, 0), -0.816, 1e-12);
    check_rel("Z_mid", grid_z(&g65, 32), 0.0,   1e-15);
    check_rel("Z_max", grid_z(&g65, 64), 0.816, 1e-12);

    double V_exact = plasma_volume(&mach);

    unsigned char *m65 = calloc(65u * 65u, sizeof(unsigned char));
    check_true("calloc m65", m65 != NULL);
    if (m65) {
        bad = mach;
        bad.a = NAN;
        m65[0] = 1u;
        check_true("mask_build(a=NaN) rejete et remis a zero",
                   mask_build(m65, &g65, &bad) == -1 && m65[0] == 0u);
        check_true("mask_build 65x65", mask_build(m65, &g65, &mach) == 0);
        check_rel("volume masque 65x65", mask_volume(m65, &g65), V_exact, 2e-2);
        free(m65);
    }

    Grid g129;
    check_true("grid_init 129x129", grid_init(&g129, &mach, 129, 129) == 0);
    unsigned char *m129 = calloc(129u * 129u, sizeof(unsigned char));
    check_true("calloc m129", m129 != NULL);
    if (m129) {
        check_true("mask_build 129x129", mask_build(m129, &g129, &mach) == 0);
        check_rel("volume masque 129x129", mask_volume(m129, &g129), V_exact, 1e-2);
        free(m129);
    }

    /* 6. Export CSV et en-tete de tracabilite CA6 */
    Grid g5;
    Field f5;
    check_true("grid_init 5x5", grid_init(&g5, &mach, 5, 5) == 0);
    check_true("field_alloc 5x5", field_alloc(&f5, &g5) == 0);
    check_true("io_write_csv(NULL) rejete", io_write_csv("x.csv", NULL, &mach) == -1);
    check_true("io_write_csv(chemin invalide) rejete",
               io_write_csv("/nonexistent_tokamak_dir/x.csv", &f5, &mach) == -1);

    const char *tmp_csv = "test_trace_s1.csv";
    check_true("io_write_csv nominal", io_write_csv(tmp_csv, &f5, &mach) == 0);
    FILE *fp = fopen(tmp_csv, "r");
    check_true("relecture CSV temporaire", fp != NULL);
    if (fp) {
        char line[512] = {0};
        check_true("lecture en-tete CSV", fgets(line, (int)sizeof(line), fp) != NULL);
        check_true("en-tete contient git=", strstr(line, "# git=") == line);
        check_true("en-tete contient R0=1", strstr(line, "R0=1 ") != NULL);
        fclose(fp);
    }
    remove(tmp_csv);
    field_free(&f5);

    return (failures == 0) ? 0 : 1;
}



