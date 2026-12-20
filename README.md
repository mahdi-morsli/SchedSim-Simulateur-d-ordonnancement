# SchedSim-Simulateur-d-ordonnancement

SchedSim est un simulateur en ligne de commande écrit en C permettant de modéliser, exécuter et comparer différents algorithmes d'ordonnancement de tâches (CPU scheduling). Il calcule automatiquement les métriques clés telles que le temps d'attente moyen et le temps de retour moyen.

📋 Fonctionnalités

Gestion des tâches :

Génération aléatoire de tâches (avec un nombre personnalisable, jusqu'à 100 tâches).

Saisie manuelle avec validation des entrées (temps d'arrivée, durée d'exécution, priorité).

Affichage détaillé de la liste des tâches et de leurs résultats de simulation.

Réinitialisation des résultats de simulation ou de la base de données complète.

Algorithmes d'ordonnancement (non préemptifs) :

FCFS (First Come, First Served) : Premier arrivé, premier servi.

SJF (Shortest Job First) : Exécute la tâche la plus courte disponible en premier.

Par priorité : Exécute la tâche ayant la plus haute priorité (1 = la plus haute, 10 = la plus basse).

Analyse & Comparaison :

Calcul du temps d'attente moyen et du temps de retour moyen.

Mode Comparaison qui exécute les trois algorithmes sur le même jeu de tâches et affiche un tableau récapitulatif comparatif.

📁 Structure du projet

.
├── main.c                # Point d'entrée, gestion des arguments CLI et menus interactifs
├── module_data.h / .c    # Structure Task, génération aléatoire, saisie et validation
├── module_database.h/.c  # Structure TaskDatabase et gestion de la base de tâches
├── module_simulation.h/.c# Implémentation des algorithmes FCFS, SJF, Priorité et comparaison
├── makefile              # Script de compilation GNU Make
├── compile.bat           # Script de compilation rapide pour Windows
└── bin/                  # Dossier contenant l'exécutable compilé (schedsim.exe)


⚙️ Prérequis

Un compilateur C compatible C99 (ex: gcc via MinGW sur Windows, ou GCC sur Linux/macOS).

(Optionnel) make si vous utilisez le makefile.

🚀 Compilation

Option 1 : Sous Windows (Script Batch)

Assurez-vous que le dossier bin existe (créez-le si nécessaire), puis exécutez le script batch :

mkdir bin
compile.bat


(Le script exécute : gcc -g -std=c99 -Wall -Wextra -o bin/schedsim.exe main.c module_data.c module_database.c module_simulation.c)

Option 2 : Avec le Makefile

Si vos fichiers sources sont placés dans un dossier src/ comme configuré dans le makefile :

make all       # Compile le projet
make debug     # Compile avec les flags de débogage (-DDEBUG -O0)
make clean     # Nettoie les fichiers objets et l'exécutable
make help      # Affiche l'aide des commandes disponibles


Notes importantes sur les fichiers fournis :

Dans le makefile, vérifiez la ligne OBJS = ... (une parenthèse fermante ) en trop est présente à la fin de la ligne).

Le fichier module_database.c doit contenir l'implémentation des fonctions déclarées dans module_database.h (init_database, add_task, display_all_tasks, clear_database, sort_by_arrival, copy_database, calculate_average_waiting, calculate_average_turnaround).

💻 Utilisation

Lancement standard

bin\schedsim.exe


Lancement avec génération automatique de tâches

Vous pouvez passer un argument N ($1 \le N \le 100$) au démarrage pour générer automatiquement N tâches aléatoires :

bin\schedsim.exe 5


Menu principal

Une fois lancé, le programme propose les options suivantes :

=== SCHEDSIM - SIMULATEUR D'ORDONNANCEMENT ===
1. Generer des taches aleatoires
2. Saisir des taches manuellement
3. Afficher la liste des taches
4. Simuler l'execution
5. Reinitialiser les resultats de simulation
6. Comparer les algorithmes
7. Reinitialiser la base de donnees
0. Quitter


📊 Métriques calculées

Temps d'attente (Waiting Time) : Temps passé par une tâche en attente avant le début de son exécution :


$$\text{Temps d'attente} = \text{Temps de début} - \text{Temps d'arrivée}$$

Temps de retour (Turnaround Time) : Temps total écoulé entre l'arrivée de la tâche et la fin de son exécution :


$$\text{Temps de retour} = \text{Temps d'attente} + \text{Durée d'exécution}$$

🛠️ Limites techniques (module_data.h)

Constante

Valeur

Description

MAX_TASKS

100

Nombre maximal de tâches dans la base de données

MAX_DURATION

100

Durée d'exécution maximale lors de la génération aléatoire

MAX_PRIORITY

10

Priorité maximale (1 = la plus haute, 10 = la plus basse)
