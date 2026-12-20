#ifndef MODULE_DATA_H
#define MODULE_DATA_H

#define MAX_TASKS 100
#define MAX_ID 9999
#define MAX_DURATION 100
#define MAX_PRIORITY 10

// Structure représentant une tâche
typedef struct {
    int id;           // Identifiant unique
    int arrival;      // Temps d'arrivée (≥ 0)
    int duration;     // Durée d'exécution (≥ 1)
    int priority;     // Priorité (1 = plus haute, 10 = plus basse)
    int waiting_time; // Temps d'attente (calculé lors de la simulation)
    int turnaround_time; // Temps de retour (calculé lors de la simulation)
} Task;

// Prototypes des fonctions
void generate_random_tasks(Task tasks[], int n, int seed);
int input_task_manually(Task *task, int next_id);
int validate_task(const Task *task);
void display_task(const Task *task);

#endif