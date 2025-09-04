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
            // Ensure the vehicle does not spawn on the borders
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

//meme que la version normale mais avec ajout des distributuions des lignes et colonnes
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


//placer des feux de signalisation à certaines intersections sur la carte en
 // Vérifiant si le point actuel fait partie d'une intersection
 //au dessus ou à droite de l'intersection 
  //puis rallouer la mémoire pour ajuster le nombre reel des feux rouges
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




carte m_global;
pthread_mutex_t carte_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t feux_mutex = PTHREAD_MUTEX_INITIALIZER;

//Si le chemin est dégagé ou pas 
int verifier_chemin_libre(carte *m, int x, int y) {
    int ligne_centrale = m->n_lignes / 2;
    int colonne_centrale = m->n_colonnes / 2;
    if (y == colonne_centrale) {
        if (x + 1 < m->n_lignes && m->carte_binaire[x + 1][y] != 3) {
            return 1;
        }
    } else if (x==ligne_centrale) {
        if (y + 1 < m->n_colonnes && m->carte_binaire[x][y + 1] != 3) {
            return 1;
        }
    }
    return 0;
}

//vérifier si un véhicule peut se déplacer à partir de sa position actuelle en vérifiant la validité de son chemin
int vehicule_valide(carte *m, int vehicule_index) {
    int ligne_centrale = m->n_lignes / 2;
    int colonne_centrale = m->n_colonnes / 2;
    int res = 1 ;
    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;
    if (y == colonne_centrale){
        for(int i = x+1 ; i < m->n_lignes-1 ; i++ ){
            res = res && verifier_chemin_libre(m,x,y);
            x ++ ;
        }
    }
    else if ( x == ligne_centrale){
        for(int i = y+1 ; i < m->n_colonnes-1 ; i++ ){
            res = res && verifier_chemin_libre(m,x,y);
            y ++ ;
        }
    }

    m->table_de_vehicules[vehicule_index].status = res ;
    return res;


}

//verifeir si le véhicule peut encore se déplacer ou pas
int vehicules_bloques(carte *m) {
    for (int i = 0; i < m->n_veh; i++) {
        if (vehicule_valide(m, i)) {
            return 0;
        }
    }
    return 1;
}

//Deplacer le vehicule vers le bas et effacer les anciennes positions
void bouge_bas(carte *m, int vehicule_index) {

    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;



    m->table_de_vehicules[vehicule_index].x_actuel ++;

    m->carte_binaire[x][y] = 2;
    m->carte_binaire[m->table_de_vehicules[vehicule_index].x_actuel][y] = 3;
}

//Deplacer le vehicule vers la droite et effacer les anciennes ppositions
void bouge_droite(carte *m, int vehicule_index) {


    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;



    m->table_de_vehicules[vehicule_index].y_actuel ++;

    m->carte_binaire[x][y] = 1;  
    m->carte_binaire[x][m->table_de_vehicules[vehicule_index].y_actuel] = 3;
}

//deplacer les vehicules possibles 
void deplacer_vehicule(carte *m) {
    while (!vehicules_bloques(m)){
        int v;
        for (int i = 0; i < m->n_veh; i++) {


        while (vehicule_valide(m,i)) {
            if (m->table_de_vehicules[i].d == RIGHT) {
                if (m->table_de_vehicules[i].y_actuel < m->n_colonnes - 1) {
                    bouge_droite(m, i);
                } else {
                    m->table_de_vehicules[i].status = 0;
                    m->carte_binaire[m->table_de_vehicules[i].x_actuel][m->table_de_vehicules[i].y_actuel] = 1;
                    break;
                }
            } else if (m->table_de_vehicules[i].d == DOWN) {
                if (m->table_de_vehicules[i].x_actuel < m->n_lignes - 1) {
                    bouge_bas(m, i);
                } else {
                    m->table_de_vehicules[i].status = 0;
                    m->carte_binaire[m->table_de_vehicules[i].x_actuel][m->table_de_vehicules[i].y_actuel] = 2;
                    break;
                }
            }
            afficher_carte(m);
            sleep(1); //Pause visuelle entre chaque mouvement
        }

    }
    afficher_carte(m);
    sleep(1);
    }

}

//Partie concurrente:
//Verifier si une position donnée est en dehors de slimites de la carte
int position_hors_limites(carte *m, int x, int y) {

    if (x <= 0 || x >= m->n_lignes || y <= 0 || y + 1 >= m->n_colonnes) {
        return 1;
    }
    return 0;
}

/*int vehicule_valide_p1(carte *m, int vehicule_index) {
    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;


    if (x >= m->n_lignes || y >= m->n_colonnes)
        return 0;

    if (m->table_de_vehicules[vehicule_index].d == RIGHT) {
        if (y + 1 < m->n_colonnes) {
            if (m->carte_binaire[x][y + 1] == 4) { // Check for traffic light
                for (int k = 0; k < m->n_feux; k++) {
                    if (m->feux_positions[k].x == x && m->feux_positions[k].y == y + 1) {
                        return m->feux_positions[k].etat == 'V'; // Move only if green
                    }
                }
            }
            return m->carte_binaire[x][y + 1] != 3; // Check for road blockage with another vehicule
        }
    } else if (m->table_de_vehicules[vehicule_index].d == UP) {
        if (x + 1 < m->n_lignes) {
            if (m->carte_binaire[x + 1][y] == 4) {
                for (int k = 0; k < m->n_feux; k++) {
                    if (m->feux_positions[k].x == x + 1 && m->feux_positions[k].y == y) {
                        return m->feux_positions[k].etat == 'V';
                    }
                }
            }
            return m->carte_binaire[x + 1][y] != 3;
        }
    }

    return 0;
}
*/
// Verifie si un vehicule peut avancer dans sa direction actuelle sans rencontrer
int vehicule_valide_p2(carte *m, int vehicule_index) {
    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;

    if (x < 0 || x >= m->n_lignes || y < 0 || y >= m->n_colonnes)
        return 0;


    if (m->table_de_vehicules[vehicule_index].d == RIGHT) {
        if (y + 1 < m->n_colonnes) {

            if (m->carte_binaire[x - 1][y ] == 5) {
                for (int k = 0; k < m->n_feux; k++) {
                    if (m->feux_positions[k].x == x - 1 && m->feux_positions[k].y == y ) {
                        // Move only if the light is green
                        if (m->feux_positions[k].etat == 'V') {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                }
            }

            return m->carte_binaire[x][y + 1] != 3;
        }
    }

    else if (m->table_de_vehicules[vehicule_index].d == UP) {
        if (x - 1 >= 0) {

            if (m->carte_binaire[x  ][y + 1] == 4) {
                for (int k = 0; k < m->n_feux; k++) {
                    if (m->feux_positions[k].x == x   && m->feux_positions[k].y == y + 1) {

                        if (m->feux_positions[k].etat == 'V') {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                }
            }

            return m->carte_binaire[x - 1][y] != 3;
        }
    }


    return 0;
}

void bouge_droite_p2(carte *m, int vehicule_index) {
    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;

    m->carte_binaire[x][y] = 1;


    m->table_de_vehicules[vehicule_index].y_actuel++;




        m->carte_binaire[x][m->table_de_vehicules[vehicule_index].y_actuel] = 3;

}

void move_up_p2(carte *m, int vehicule_index) {
    int x = m->table_de_vehicules[vehicule_index].x_actuel;
    int y = m->table_de_vehicules[vehicule_index].y_actuel;

    m->carte_binaire[x][y] = 2;

    m->table_de_vehicules[vehicule_index].x_actuel--;


        m->carte_binaire[m->table_de_vehicules[vehicule_index].x_actuel][y] = 3;

}

//Gerer les feux de circulation dans un système multithread
void *gestion_feu(void *arg) {
    feu *f = (feu *)arg;

    while (1) {
        pthread_mutex_lock(&feux_mutex); 
        if (f->etat == 'R') {
            f->etat = 'V';
        } else {
            f->etat = 'R';
        }

        pthread_mutex_unlock(&feux_mutex);

        sleep(5); // pause 5s temporisation 
    }
    return NULL;
}

//Demarrer les threads
void lancer_feux_threads(carte *m) {
    m->threads_feux = (pthread_t *)malloc(m->n_feux * sizeof(pthread_t));
    if (!m->threads_feux) {
        exit(1);
    }

    for (int i = 0; i < m->n_feux; i++) {
        if (pthread_create(&m->threads_feux[i], NULL, gestion_feu, (void *)&m->feux_positions[i]) != 0) {
            exit(1);
        }
    }
    printf("All threads started.\n");
}


void afficher_carte_p2(carte *m) {
    pthread_mutex_lock(&feux_mutex); // Lock to safely access shared feux_positions
    effacEcran();

    for (int i = 0; i < m->n_lignes; i++) {
        for (int j = 0; j < m->n_colonnes; j++) {
            char output = ' ';

            if (m->carte_binaire[i][j] == 1) {
                output = '-';
            } else if (m->carte_binaire[i][j] == 2) {
                output = '|';
            } else if (m->carte_binaire[i][j] == 3) {
                output = '*';
            } else if (m->carte_binaire[i][j] == 4 || m->carte_binaire[i][j] == 5) {

                for (int k = 0; k < m->n_feux; k++) {
                    if (m->feux_positions[k].x == i && m->feux_positions[k].y == j) {
                        output = m->feux_positions[k].etat; // 'R' or 'V'
                        break;
                    }
                }
            }

            printf("%c", output);
        }
        printf("\n");
    }

    pthread_mutex_unlock(&feux_mutex); 
}

//Deplacer le vehicule sous les threads
void *deplacer_vehicule_p2(void *arg) {
    int vehicule_index = *((int *)arg);
    free(arg);

    while (1) {
        pthread_mutex_lock(&m_global.lock);

        int x = m_global.table_de_vehicules[vehicule_index].x_actuel;
        int y = m_global.table_de_vehicules[vehicule_index].y_actuel;


        if (x == -1 || y == -1) {
            pthread_mutex_unlock(&m_global.lock);
            break;
        }


        if (m_global.table_de_vehicules[vehicule_index].d == RIGHT) {
            if (vehicule_valide_p2(&m_global, vehicule_index)) {
                bouge_droite_p2(&m_global, vehicule_index);
            }
            else if (position_hors_limites(&m_global, x , y))
                m_global.carte_binaire[x][y] = 1;
             else {
                pthread_mutex_unlock(&m_global.lock);
                sleep(1);
                continue;
            }
        } else if (m_global.table_de_vehicules[vehicule_index].d == UP) {
            if (vehicule_valide_p2(&m_global, vehicule_index)) {
                move_up_p2(&m_global, vehicule_index);
            }
            else if(position_hors_limites(&m_global, x , y))
                m_global.carte_binaire[x][y] = 2;
             else {
                pthread_mutex_unlock(&m_global.lock);
                sleep(1);
                continue;
            }
        }

        pthread_mutex_unlock(&m_global.lock);

        sleep(1);
    }
    pthread_exit(NULL);
}



void *update_carte_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&m_global.lock);
        afficher_carte_p2(&m_global);
        pthread_mutex_unlock(&m_global.lock);
        sleep(1);
    }
    pthread_exit(NULL);
}

void lancer_deplacement(carte *m) {
    pthread_mutex_init(&m->lock, NULL);

    for (int i = 0; i < m->n_veh; i++) {
        pthread_t thread_id;
        int *vehicule_index = malloc(sizeof(int));
        if (!vehicule_index) {
            perror("Failed to allocate memory for vehicle index");
            exit(EXIT_FAILURE);
        }

        *vehicule_index = i;

        if (pthread_create(&thread_id, NULL, deplacer_vehicule_p2, vehicule_index) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }

        sleep(1);
    }
}


void display_menu() {
    printf("########################################\n");
    printf("              Choisis une version         \n");
    printf("########################################\n");
    printf("1.Version avec threads\n");
    printf("2. Version sans threads\n");
    printf("########################################\n");
    printf("Entrer 1 ou 2 : ");
}

int main() {
    int n;


    display_menu();
    while (scanf("%d", &n) != 1 || (n != 1 && n != 2)) {

        printf("Invalid input. Please enter 1 or 2: ");
        while (getchar() != '\n');
    }

    if (n == 1) {

        srand(time(NULL));

        lire_carte("carte.txt", &m_global);
        generer_carte_binaire(&m_global);
        placer_vehicule(&m_global);
        afficher_carte(&m_global);

        int v;
        for (int i = 0; i < m_global.n_veh; i++) {
            v = vehicule_valide(&m_global, i);
            printf("Vehicle %d: Valid = %d\n", i + 1, v);
        }

        deplacer_vehicule(&m_global);

    } else if (n == 2) {
        pthread_t g_feu, carte_thread;

        srand(time(NULL));

        lire_carte_conc("carte.txt", &m_global);
        generer_carte_binaire_conc(&m_global);
        placement_signalisations(&m_global);
        placer_vehicule_conc(&m_global);
        afficher_carte_p2(&m_global);

        lancer_feux_threads(&m_global);

       
        if (pthread_create(&carte_thread, NULL, update_carte_thread, NULL) != 0) {
            perror("Failed to create carte display thread");
            exit(EXIT_FAILURE);
        }

        lancer_deplacement(&m_global);

        pthread_join(carte_thread, NULL);
        pthread_mutex_destroy(&m_global.lock);
    }

    return 0;
}
