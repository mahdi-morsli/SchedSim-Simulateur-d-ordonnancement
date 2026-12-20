#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "module_data.h"


void generate_random_tasks(Task tasks[], int n, int seed) {
    srand(seed);
    
    for (int i = 0; i < n; i++) {
        tasks[i].id = i + 1;
        tasks[i].arrival = rand() % 20;          
        tasks[i].duration = 1 + rand() % MAX_DURATION;
        tasks[i].priority = 1 + rand() % MAX_PRIORITY; 
        tasks[i].waiting_time = 0;
        tasks[i].turnaround_time = 0;
    }
}

int input_task_manually(Task *task, int next_id) {
    printf("\n--- Saisie de la tache %d ---\n", next_id);
    
    task->id = next_id;
    
    printf("Temps d'arrivee (>= 0) : ");
    scanf("%d", &task->arrival);
    
    printf("Duree d'execution (>= 1) : ");
    scanf("%d", &task->duration);
    
    printf("Priorite (1-10, 1=plus haute) : ");
    scanf("%d", &task->priority);
    
    task->waiting_time = 0;
    task->turnaround_time = 0;
    
    return validate_task(task);
}


int validate_task(const Task *task) {
    if (task->arrival < 0) {
        printf("Erreur : Temps d'arrivee negatif\n");
        return 0;
    }
    
    if (task->duration < 1) {
        printf("Erreur : Duree d'execution invalide\n");
        return 0;
    }
    
    if (task->priority < 1 || task->priority > MAX_PRIORITY) {
        printf("Erreur : Priorite doit etre entre 1 et %d\n", MAX_PRIORITY);
        return 0;
    }
    
    return 1;
}


void display_task(const Task *task) {
    printf("Tache %03d | Arrivee: %3d | Duree: %3d | Priorite: %2d", 
           task->id, task->arrival, task->duration, task->priority);
    
    if (task->waiting_time >= 0 || task->turnaround_time >= 0) {
        printf(" | Attente: %3d | Retour: %3d", 
               task->waiting_time, task->turnaround_time);
    }
    printf("\n");
}