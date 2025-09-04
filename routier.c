#include "traffic.h"

//lire les informations de base sur une carte à partir d'un fichier texte
void lire_carte(const char *fichier, carte *m) {

    FILE *file = fopen(fichier, "r");
    if (file == NULL) {
        perror("Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }


    if (fscanf(file, "%d %d", &m->n_lignes, &m->n_colonnes) != 2) {
        printf("Erreur lors de la lecture des deux premiers nombres.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }


    if (fscanf(file, "%d", &m->n_veh) != 1) {
        printf("Erreur lors de la lecture du troisi�me nombre.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }


    fclose(file);
}

//Effacer l'ecran: 
void effacEcran(){
    int n;
    for (n = 0; n < 10; n++)
        printf( "\n\n\n\n\n\n\n" );
}

//Affiche une representation visuelle de la carte binaire
void afficher_carte(carte *m){

    effacEcran();

    for (int i = 0; i < m->n_lignes; i++) {
        for (int j = 0; j < m->n_colonnes; j++) {
            if(m->carte_binaire[i][j] == 2)
                printf("|");
            else if(m->carte_binaire[i][j] == 1)
                printf("-");
            else if(m->carte_binaire[i][j] == 3)
                printf("*");
            else if(m->carte_binaire[i][j] == 4)
                printf("R");
            else if(m->carte_binaire[i][j] == 5)
                printf("V");
            else printf(" ");
        }
        printf("\n");
        }

}

//initialiser et génèrer une matrice binaire pour représenter une carte en mémoire
void generer_carte_binaire(carte *m) {

    m->carte_binaire = (int **)malloc(m->n_lignes * sizeof(int *));
    for (int i = 0; i < m->n_lignes; i++) {
        m->carte_binaire[i] = (int *)malloc(m->n_colonnes * sizeof(int));
    }

    int ligne_centrale = m->n_lignes / 2;
    int colonne_centrale = m->n_colonnes / 2;


    for (int i = 0; i < m->n_lignes; i++) {
        for (int j = 0; j < m->n_colonnes; j++) {
            if (j == colonne_centrale) {
                m->carte_binaire[i][j] = 2;
            }
            else if (i == ligne_centrale){
               m->carte_binaire[i][j] = 1;
            }
             else {
                m->carte_binaire[i][j] = 0;
            }
        }
    }
}

//Afficher les valuers numériques de la carte binaire
void afficher_num_carte_binaire(carte *m) {
    for (int i = 0; i < m->n_lignes; i++) {
        for (int j = 0; j < m->n_colonnes; j++) {
            printf("%d ", m->carte_binaire[i][j]);
        }
        printf("\n");
    }
}

//vérifier si des coordonnées spécifiques (x, y) sont valides sur la carte
int est_deplacement_possible(carte *m, int x, int y) {
    if (!(m->carte_binaire[x][y] == 1 || m->carte_binaire[x][y] == 2)) {
        return 0;
    }

    return 1;
}

//Placer les vehicules aléatoirement dans la carte sans qu'ils soient sur les bords(0,pos-1) 
void placer_vehicule(carte *m) {
    int ligne_centrale = m->n_lignes / 2;
    int colonne_centrale = m->n_colonnes / 2;

    m->table_de_vehicules = (vehicule *)malloc(m->n_veh * sizeof(vehicule));

    for (int j = 0; j < m->n_veh; j++) {
        int valid = 0, x, y;

        do {
            x = 1 + rand() % (m->n_lignes - 2);
            y = 1 + rand() % (m->n_colonnes - 2);
            valid = est_deplacement_possible(m, x, y);
        } while (!valid);

        m->table_de_vehicules[j].x_actuel = x;
        m->table_de_vehicules[j].y_actuel = y;
        m->table_de_vehicules[j].status = 1;

        m->carte_binaire[x][y] = 3;

        if(x == ligne_centrale)
            m->table_de_vehicules[j].d = RIGHT;
        else if (y == colonne_centrale)
            m->table_de_vehicules[j].d = DOWN;
    }
}



// Partie concurrente:

//meme que la version normale mais avec ajout de modification des nombres de lignes et colonnes
void lire_carte_conc(const char *fichier, carte *m) {
    FILE *file = fopen(fichier, "r");
    if (file == NULL) {
        perror("Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    if (fscanf(file, "%d %d", &m->n_lignes, &m->n_colonnes) != 2) {
        printf("Erreur lors de la lecture des dimensions de la carte.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    if (fscanf(file, "%d", &m->n_veh) != 1) {
        printf("Erreur lors de la lecture du nombre de v�hicules.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }


    if (fscanf(file, "%d %d", &m->n_horiz_routes, &m->n_vert_routes) != 2) {
        printf("Erreur lors de la lecture des routes horizontales et verticales.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fclose(file);
}

//meme que la version normale mais avec avec ajout des distributuions des lignes et colonnes
void generer_carte_binaire_conc(carte *m) {

    m->carte_binaire = (int **)malloc(m->n_lignes * sizeof(int *));
    for (int i = 0; i < m->n_lignes; i++) {
        m->carte_binaire[i] = (int *)malloc(m->n_colonnes * sizeof(int));
    }


    for (int i = 0; i < m->n_lignes; i++) {
        for (int j = 0; j < m->n_colonnes; j++) {
            m->carte_binaire[i][j] = 0;
        }
    }


    int espacement_horiz = m->n_lignes / (m->n_horiz_routes + 1);
    for (int k = 1; k <= m->n_horiz_routes; k++) {
        int row = k * espacement_horiz;
        for (int j = 0; j < m->n_colonnes; j++) {
            m->carte_binaire[row][j] = 1;
        }
    }


    int espacement_vertic = m->n_colonnes / (m->n_vert_routes + 1);
    for (int k = 1; k <= m->n_vert_routes; k++) {
        int col = k * espacement_vertic;
        for (int i = 0; i < m->n_lignes; i++) {
            m->carte_binaire[i][col] = 2;
        }
    }
}

//Placer les vehicules sur la carte 
void placer_vehicule_conc(carte *m) {

    m->table_de_vehicules = (vehicule *)malloc(m->n_veh * sizeof(vehicule));

    for (int j = 0; j < m->n_veh; j++) {
        int valid = 0, x, y;

        do {

            x = rand() % m->n_lignes;
            y = rand() % m->n_colonnes;


            if (m->carte_binaire[x][y] == 1 || m->carte_binaire[x][y] == 2) {
                valid = 1;


                for (int k = 0; k < j; k++) {
                    if ((m->table_de_vehicules[k].x_actuel == x &&
                        m->table_de_vehicules[k].y_actuel == y )||
                        m->carte_binaire[x][y] == 4 || m->carte_binaire[x][y] == 5)   {
                        valid = 0;
                        break;
                    }
                }
            }
        } while (!valid);


        m->table_de_vehicules[j].x_actuel = x;
        m->table_de_vehicules[j].y_actuel = y;
        m->table_de_vehicules[j].status = 1;


        if (m->carte_binaire[x][y] == 1)
            m->table_de_vehicules[j].d =RIGHT;
        else if (m->carte_binaire[x][y] == 2)
            m->table_de_vehicules[j].d = UP;


        m->carte_binaire[x][y] = 3;


    }
}

void placement_signalisations(carte *m) {
    m->n_feux = 0;
    m->feux_positions = (feu *)malloc(m->n_lignes * m->n_colonnes * sizeof(feu));

    for (int i = 1; i < m->n_lignes - 1; i++) {
        for (int j = 1; j < m->n_colonnes - 1; j++) {
          
            if ((m->carte_binaire[i][j] == 1 &&
                 (m->carte_binaire[i - 1][j] == 2 || m->carte_binaire[i - 1][j] == 3) &&
                 (m->carte_binaire[i + 1][j] == 2 || m->carte_binaire[i + 1][j] == 3)) ||
                (m->carte_binaire[i][j] == 2 &&
                 (m->carte_binaire[i][j - 1] == 1 || m->carte_binaire[i][j - 1] == 3) &&
                 (m->carte_binaire[i][j + 1] == 1 || m->carte_binaire[i][j + 1] == 3))) {

        
                m->feux_positions[m->n_feux].etat = 'R'; 
                m->feux_positions[m->n_feux].x = i+1; 
                m->feux_positions[m->n_feux].y = j+1;
                m->carte_binaire[i + 1][j + 1] = 4; 
                m->n_feux++;

                m->feux_positions[m->n_feux].etat = 'V'; 
                m->feux_positions[m->n_feux].x = i - 1;
                m->feux_positions[m->n_feux].y = j - 1; 
                m->carte_binaire[i - 1][j - 1] = 5;
                m->n_feux++;
            }
        }
    }
    m->feux_positions = realloc(m->feux_positions, m->n_feux * sizeof(feu));
}












