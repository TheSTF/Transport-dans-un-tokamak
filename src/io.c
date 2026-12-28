#include "io.h"
#include <stddef.h>
#include <stdio.h>

#ifndef GIT_HASH
#define GIT_HASH "unknown"
#endif

int io_write_csv(const char *path, const Field *f, const Params *p) {
    if (!path || !f || !f->g || !f->v || f->g->nr < 2 || f->g->nz < 2) {
        return -1;
    }
    FILE *fp = fopen(path, "w");
    if (!fp) {
        return -1;
    }

    int rc_hdr;
    if (p) {
        rc_hdr = fprintf(fp,
            "# git=%s nr=%d nz=%d R0=%.8g a=%.8g kappa=%.8g delta=%.8g "
            "B0=%.8g Ip=%.8g n=%.8g M=%.8g Zeff=%.8g chi=%.8g "
            "T_edge=%.8g P_nbi_nom=%.8g sigma_nbi=%.8g\n",
            GIT_HASH, f->g->nr, f->g->nz,
            p->R0, p->a, p->kappa, p->delta,
            p->B0, p->Ip, p->n, p->M, p->Zeff, p->chi,
            p->T_edge, p->P_nbi_nom, p->sigma_nbi);
    } else {
        rc_hdr = fprintf(fp, "# git=%s nr=%d nz=%d\n",
                         GIT_HASH, f->g->nr, f->g->nz);
    }
    if (rc_hdr < 0 || fprintf(fp, "R,Z,value\n") < 0) {
        fclose(fp);
        remove(path);
        return -1;
    }

    size_t nr = (size_t)f->g->nr;
    for (int j = 0; j < f->g->nz; ++j) {
        double Z = grid_z(f->g, j);
        size_t row = (size_t)j * nr;
        for (int i = 0; i < f->g->nr; ++i) {
            double R = grid_r(f->g, i);
            if (fprintf(fp, "%.17g,%.17g,%.17g\n",
                        R, Z, f->v[(size_t)i + row]) < 0) {
                fclose(fp);
                remove(path);
                return -1;
            }
        }
    }

    int had_err = ferror(fp);
    int rc_close = fclose(fp);
    if (had_err || rc_close != 0) {
        remove(path);
        return -1;
    }
    return 0;
}