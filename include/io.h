#ifndef TOKAMAK_IO_H
#define TOKAMAK_IO_H

#include "grid.h"

<<<<<<< HEAD
/* Ecrit un champ 2D (R, Z, value) avec en-tete de tracabilite (CA6).
 * Si p != NULL, les parametres physiques sont inclus dans la ligne # git=...
 * Note : io_write_vtk sera expose lors de son implementation au jalon S4. */
int io_write_csv(const char *path, const Field *f, const Params *p);
=======
/* fonctions d'ecriture de fichiers */

int io_write_csv(const char *path, const Field *f);
int io_write_vtk(const char *path, const Field *f);
>>>>>>> 024bcc128ac2165626ed46222556c63e7df50e42

#endif /* TOKAMAK_IO_H */