#ifndef STATS_H
#define STATS_H

typedef struct {
    int number_of_steps;
    int quantity_of_extracted_resources;
    int number_of_collected_first_aid_kits;
    int number_of_defeated_opponents;
    int maximum_reached_floor;
    int maximum_damage_dealt_in_a_single_hit;
    int maximum_damage_received_in_a_single_hit;
    int minimum_real_time_spent_completing_a_level;
    int total_real_time_spent_playing_as_this_character;
} Stats;

#endif