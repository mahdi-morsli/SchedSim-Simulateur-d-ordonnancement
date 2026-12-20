#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "module_simulation.h"


void simulate_fcfs(TaskDatabase *db) {
    if (db->count == 0) {
        printf("Aucune tache a simuler.\n");
        return;
    }
    
 
    reset_simulation_results(db);
    
    
    sort_by_arrival(db);
    
    int current_time = 0;
    
    printf("\n=== SIMULATION FCFS ===\n");
    printf("Ordre d'execution : ");
    
    for (int i = 0; i < db->count; i++) {
        
        if (current_time < db->tasks[i].arrival) {
            current_time = db->tasks[i].arrival;
        }
        
        
        db->tasks[i].waiting_time = current_time - db->tasks[i].arrival;
        db->tasks[i].turnaround_time = db->tasks[i].waiting_time + db->tasks[i].duration;
        
      
        printf("T%d ", db->tasks[i].id);
        
        
        current_time += db->tasks[i].duration;
    }
    
    printf("\nTemps d'attente moyen : %.2f\n", calculate_average_waiting(db));
    printf("Temps de retour moyen : %.2f\n", calculate_average_turnaround(db));
    printf("========================\n");
}


void simulate_sjf(TaskDatabase *db) {
    if (db->count == 0) {
        printf("Aucune tache a simuler.\n");
        return;
    }
    
    reset_simulation_results(db);
    
    TaskDatabase temp_db;
    copy_database(db, &temp_db);
    sort_by_arrival(&temp_db);
    
    int completed = 0;
    int current_time = 0;
    int executed[MAX_TASKS] = {0};
    
    printf("\n=== SIMULATION SJF ===\n");
    printf("Ordre d'execution : ");
    
    while (completed < temp_db.count) {
        int shortest_index = -1;
        int shortest_duration = INT_MAX;
        
        
        for (int i = 0; i < temp_db.count; i++) {
            if (!executed[i] && temp_db.tasks[i].arrival <= current_time) {
                if (temp_db.tasks[i].duration < shortest_duration) {
                    shortest_duration = temp_db.tasks[i].duration;
                    shortest_index = i;
                }
            }
        }
        
      
        if (shortest_index == -1) {
            current_time++;
            continue;
        }
        
        
        temp_db.tasks[shortest_index].waiting_time = current_time - temp_db.tasks[shortest_index].arrival;
        temp_db.tasks[shortest_index].turnaround_time = temp_db.tasks[shortest_index].waiting_time + 
                                                      temp_db.tasks[shortest_index].duration;
        
        printf("T%d ", temp_db.tasks[shortest_index].id);
        
        current_time += temp_db.tasks[shortest_index].duration;
        executed[shortest_index] = 1;
        completed++;
    }
    
    
    for (int i = 0; i < temp_db.count; i++) {
        for (int j = 0; j < db->count; j++) {
            if (temp_db.tasks[i].id == db->tasks[j].id) {
                db->tasks[j].waiting_time = temp_db.tasks[i].waiting_time;
                db->tasks[j].turnaround_time = temp_db.tasks[i].turnaround_time;
                break;
            }
        }
    }
    
    printf("\nTemps d'attente moyen : %.2f\n", calculate_average_waiting(db));
    printf("Temps de retour moyen : %.2f\n", calculate_average_turnaround(db));
    printf("========================\n");
}


void simulate_priority(TaskDatabase *db) {
    if (db->count == 0) {
        printf("Aucune tache a simuler.\n");
        return;
    }
    
    reset_simulation_results(db);
    
    TaskDatabase temp_db;
    copy_database(db, &temp_db);
    sort_by_arrival(&temp_db);
    
    int completed = 0;
    int current_time = 0;
    int executed[MAX_TASKS] = {0};
    
    printf("\n=== SIMULATION PAR PRIORITE ===\n");
    printf("Ordre d'execution : ");
    
    while (completed < temp_db.count) {
        int highest_priority_index = -1;
        int highest_priority = INT_MAX; 
        
        
        for (int i = 0; i < temp_db.count; i++) {
            if (!executed[i] && temp_db.tasks[i].arrival <= current_time) {
                if (temp_db.tasks[i].priority < highest_priority) {
                    highest_priority = temp_db.tasks[i].priority;
                    highest_priority_index = i;
                }
            }
        }
        
       
        if (highest_priority_index == -1) {
            current_time++;
            continue;
        }
        
       
        temp_db.tasks[highest_priority_index].waiting_time = current_time - 
                                                           temp_db.tasks[highest_priority_index].arrival;
        temp_db.tasks[highest_priority_index].turnaround_time = 
            temp_db.tasks[highest_priority_index].waiting_time + 
            temp_db.tasks[highest_priority_index].duration;
        
        printf("T%d ", temp_db.tasks[highest_priority_index].id);
        
        current_time += temp_db.tasks[highest_priority_index].duration;
        executed[highest_priority_index] = 1;
        completed++;
    }
    
   
    for (int i = 0; i < temp_db.count; i++) {
        for (int j = 0; j < db->count; j++) {
            if (temp_db.tasks[i].id == db->tasks[j].id) {
                db->tasks[j].waiting_time = temp_db.tasks[i].waiting_time;
                db->tasks[j].turnaround_time = temp_db.tasks[i].turnaround_time;
                break;
            }
        }
    }
    
    printf("\nTemps d'attente moyen : %.2f\n", calculate_average_waiting(db));
    printf("Temps de retour moyen : %.2f\n", calculate_average_turnaround(db));
    printf("================================\n");
}


void reset_simulation_results(TaskDatabase *db) {
    for (int i = 0; i < db->count; i++) {
        db->tasks[i].waiting_time = 0;
        db->tasks[i].turnaround_time = 0;
    }
}

void compare_algorithms(TaskDatabase *original_db) {
    if (original_db->count == 0) {
        printf("Aucune tache a comparer.\n");
        return;
    }
    
    printf("\n=== COMPARAISON DES ALGORITHMES ===\n");
    printf("Nombre de taches : %d\n\n", original_db->count);
    
    
    TaskDatabase db_fcfs, db_sjf, db_priority;
    copy_database(original_db, &db_fcfs);
    copy_database(original_db, &db_sjf);
    copy_database(original_db, &db_priority);
    
    
    simulate_fcfs(&db_fcfs);
    simulate_sjf(&db_sjf);
    simulate_priority(&db_priority);
    
   
    printf("\n=== SYNTHESE COMPARATIVE ===\n");
    printf("+-----------------+---------------------+---------------------+\n");
    printf("|  Algorithme     | Attente moyenne     | Retour moyen        |\n");
    printf("+-----------------+---------------------+---------------------+\n");
    printf("| FCFS            | %.2f | %.2f |\n", 
           calculate_average_waiting(&db_fcfs), 
           calculate_average_turnaround(&db_fcfs));
    printf("| SJF             | %.2f | %.2f |\n", 
           calculate_average_waiting(&db_sjf), 
           calculate_average_turnaround(&db_sjf));
    printf("| Priorite        | %.2f | %.2f |\n", 
           calculate_average_waiting(&db_priority), 
           calculate_average_turnaround(&db_priority));
    printf("+-----------------+---------------------+---------------------+\n");
}