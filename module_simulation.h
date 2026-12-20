#ifndef MODULE_SIMULATION_H
#define MODULE_SIMULATION_H

#include "module_database.h"

// Prototypes des fonctions
void simulate_fcfs(TaskDatabase *db);
void simulate_sjf(TaskDatabase *db);
void simulate_priority(TaskDatabase *db);
void reset_simulation_results(TaskDatabase *db);
void compare_algorithms(TaskDatabase *original_db);

#endif