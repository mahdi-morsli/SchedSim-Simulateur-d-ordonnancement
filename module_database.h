#ifndef MODULE_DATABASE_H
#define MODULE_DATABASE_H

#include "module_data.h"

// Structure de la base de données
typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    int next_id;
} TaskDatabase;

// Prototypes des fonctions
void init_database(TaskDatabase *db);
int add_task(TaskDatabase *db, const Task *task);
void display_all_tasks(const TaskDatabase *db);
void clear_database(TaskDatabase *db);
void sort_by_arrival(TaskDatabase *db);
void copy_database(const TaskDatabase *src, TaskDatabase *dest);
float calculate_average_waiting(const TaskDatabase *db);
float calculate_average_turnaround(const TaskDatabase *db);

#endif