#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "module_data.h"
#include "module_database.h"
#include "module_simulation.h"


void display_menu();
void handle_generate_tasks(TaskDatabase *db);
void handle_manual_input(TaskDatabase *db);
void handle_display_tasks(TaskDatabase *db);
void handle_simulation_menu(TaskDatabase *db);

int main(int argc, char *argv[]) {
    TaskDatabase db;
    init_database(&db);
    
  
    if (argc == 2) {
        int n = atoi(argv[1]);
        if (n > 0 && n <= MAX_TASKS) {
            printf("Generation automatique de %d taches au demarrage...\n", n);
            generate_random_tasks(db.tasks, n, time(NULL));
            db.count = n;
            db.next_id = n + 1;
        } else {
            printf("Nombre invalide. Utilisation: %s N (1 <= N <= %d)\n", 
                   argv[0], MAX_TASKS);
        }
    } else if (argc > 2) {
        printf("Utilisation: %s [N]\n", argv[0]);
        printf("N : nombre de taches a generer automatiquement (optionnel)\n");
        return 1;
    }
    
    int choice;
    
    do {
        display_menu();
        printf("Votre choix : ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                handle_generate_tasks(&db);
                break;
            case 2:
                handle_manual_input(&db);
                break;
            case 3:
                handle_display_tasks(&db);
                break;
            case 4:
                handle_simulation_menu(&db);
                break;
            case 5:
                reset_simulation_results(&db);
                printf("Resultats de simulation reinitialises.\n");
                break;
            case 6:
                compare_algorithms(&db);
                break;
            case 7:
                clear_database(&db);
                printf("Base de donnees reinitialisee.\n");
                break;
            case 0:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez reessayer.\n");
        }
        
        printf("\n");
        
    } while (choice != 0);
    
    return 0;
}


void display_menu() {
    printf("\n=== SCHEDSIM - SIMULATEUR D'ORDONNANCEMENT ===\n");
    printf("1. Generer des taches aleatoires\n");
    printf("2. Saisir des taches manuellement\n");
    printf("3. Afficher la liste des taches\n");
    printf("4. Simuler l'execution\n");
    printf("5. Reinitialiser les resultats de simulation\n");
    printf("6. Comparer les algorithmes\n");
    printf("7. Reinitialiser la base de donnees\n");
    printf("0. Quitter\n");
}


void handle_generate_tasks(TaskDatabase *db) {
    int n;
    
    printf("Nombre de taches a generer (1-%d) : ", MAX_TASKS);
    scanf("%d", &n);
    
    if (n < 1 || n > MAX_TASKS) {
        printf("Nombre invalide.\n");
        return;
    }
    
    if (db->count + n > MAX_TASKS) {
        printf("Erreur : Trop de taches. Maximum : %d\n", MAX_TASKS);
        return;
    }
    
    Task temp_tasks[MAX_TASKS];
    generate_random_tasks(temp_tasks, n, time(NULL) + db->count);
    
    for (int i = 0; i < n; i++) {
        add_task(db, &temp_tasks[i]);
    }
    
    printf("%d taches generees avec succes.\n", n);
}


void handle_manual_input(TaskDatabase *db) {
    if (db->count >= MAX_TASKS) {
        printf("Base de donnees pleine.\n");
        return;
    }
    
    int n;
    printf("Nombre de taches a saisir (1-%d) : ", MAX_TASKS - db->count);
    scanf("%d", &n);
    
    if (n < 1 || n > MAX_TASKS - db->count) {
        printf("Nombre invalide.\n");
        return;
    }
    
    int added = 0;
    for (int i = 0; i < n; i++) {
        Task task;
        if (input_task_manually(&task, db->next_id)) {
            if (add_task(db, &task)) {
                added++;
            }
        } else {
            printf("Tache non ajoutee. Veuillez reessayer.\n");
            i--; 
        }
    }
    
    printf("%d taches ajoutees avec succes.\n", added);
}


void handle_display_tasks(TaskDatabase *db) {
    display_all_tasks(db);
}


void handle_simulation_menu(TaskDatabase *db) {
    int choice;
    
    do {
        printf("\n=== ALGORITHMES D'ORDONNANCEMENT ===\n");
        printf("1. FCFS (First Come First Served)\n");
        printf("2. SJF (Shortest Job First)\n");
        printf("3. Par priorite\n");
        printf("4. Calculer les metriques actuelles\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                simulate_fcfs(db);
                break;
            case 2:
                simulate_sjf(db);
                break;
            case 3:
                simulate_priority(db);
                break;
            case 4:
                if (db->count > 0) {
                    printf("\nTemps d'attente moyen : %.2f\n", 
                           calculate_average_waiting(db));
                    printf("Temps de retour moyen : %.2f\n", 
                           calculate_average_turnaround(db));
                } else {
                    printf("Aucune tache dans la base.\n");
                }
                break;
            case 0:
                printf("Retour au menu principal.\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choice != 0);
}