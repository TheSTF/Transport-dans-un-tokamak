<<<<<<< HEAD
#ifndef TOKAMAK_PARAMS_H
#define TOKAMAK_PARAMS_H

typedef struct {
    double R0;        /* grand rayon [m] */
    double a;         /* petit rayon [m] */
    double kappa;     /* allongement [-] */
    double delta;     /* triangularite [-] */
    double B0;        /* champ toroidal sur l'axe [T] */
    double Ip;        /* courant plasma [A] */
    double n;         /* densite uniforme [m^-3] */
    double M;         /* masse ionique moyenne [uma] : 2 (D pur), 2.5 (D-T) */
    double Zeff;      /* charge effective [-] : >= 1 (1 pour un plasma pur) */
    double chi;       /* diffusivite thermique transverse [m^2/s] */
    double T_edge;    /* temperature au bord du masque [keV] */
    double P_nbi_nom; /* puissance nominale NBI [W] */
    double sigma_nbi; /* largeur du depot gaussien NBI [m] */
=======
#ifndef PARAMS_H
#define PARAMS_H


/* definition de la structure params : qui contient tous les parametres du tokamak */

typedef struct t_params{
    
    double R0; /* grand rayon [m] */
    double a; /*petit rayon [m]*/
    double kappa; /*allongement [-]*/
    double delta; /* triangularité [-]*/
    double B0; /* champ toroidal sur l'axe [T]*/
    double Ip; /* courant plasma [A] */
    double n; /* densité [m^-3]*/
    double M; /* masse ionique moyenne [uma]: 2 (D pur), 2.5 (D-T)*/
    double Zeff; /* charge effective [-] : 1 pour un plasma pur*/
    double chi; /*Diffusivité thermique (m^2/s)*/
    double T_edge; /*temperature au bord [keV] */
    double P_nbi_nom; /*puissance NBI [W]*/
    double sigma_nbi; /*largeur du depot NBI [m]*/

>>>>>>> 024bcc128ac2165626ed46222556c63e7df50e42
} Params;

/* prototypes : qui permettent de manipuler les parametres du tokamak */

Params params_machine(void);
Params params_iter(void);
int    params_validate(const Params *p);
void   params_print(const Params *p);

#endif /* TOKAMAK_PARAMS_H */