#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <stdbool.h>

#define INVENTORY_SIZE 10
#define MAX_ITEMS 10
#define MAX_NAME_LEN 32
#define HOURS_PER_DAY 24
#define INITIAL_DAY 1
#define INITIAL_HOUR 8
#define MAX_LINE_LEN 1024

#define MIN_MAP_SIZE 5
#define MAX_MAP_SIZE 30
#define PERCENT 100
#define OBSTACLE_CHANCE_MIN 15
#define OBSTACLE_CHANCE_MAX 30
#define TRAP_CHANCE_MIN 5
#define TRAP_CHANCE_MAX 10
#define FOG_RADIUS 4
#define ICE_CHANCE_MIN 10
#define ICE_CHANCE_MAX 20

#define BASE_GOLD_MULTIPLIER 10
#define ADVENTURE_STEP_STAMINA 1
#define ADVENTURE_FLOOR_STAMINA 5
#define SLEEP_HOUR 8
#define NIGHT_HOUR 2

#define BASE_ATTACK 15
#define BASE_DEFENCE 2

#define DEFAULT_LAST_ACTION "Действий не было"
#define DEFAULT_LAST_RECEIVED_ITEM "Предметов не получено"
#define MOVE_UP_ACTION "Шаг вверх."
#define MOVE_DOWN_ACTION "Шаг вниз."
#define MOVE_LEFT_ACTION "Шаг влево."
#define MOVE_RIGHT_ACTION "Шаг вправо."
#define FARM_TREE_ACTION "Добыча дерева."
#define FARM_ROCK_ACTION "Добыча камня."
#define ATTACK_BOSS_ACTION "Атака на босса."

#define BASE_NUMBER_OF_STEPS 0
#define QUANTITY_OF_EXTRACTED_RESOURCES 0
#define NUMBER_OF_COLLECTED_FIRST_AID_KITS 0
#define NUMBER_OF_DEFEATED_OPPONENTS 0
#define MAXIMUM_REACHED_FLOOR 0
#define MAXIMUM_DAMAGE_DEALT_IN_A_SINGLE_HIT 0
#define MAXIMUM_DAMAGE_RECEIVED_IN_A_SINGLE_HIT 0
#define MINIMUM_REAL_TIME_SPENT_COMPLETING_A_LEVEL 0
#define TOTAL_REAL_TIME_SPENT_PLAYING_AS_THIS_CHARACTER 0

#define SAVE_PATH "save.txt"
#define BASE_NAME "ФЕРМЕР"

#endif