#include "greatest.h"
#include "elasta.h"
#include <string.h>

TEST fridge_flattening_becomes_compression_set(void) {
    ElastaComponent c; ElastaExposure e; ElastaInspection i; ElastaCard card;
    elasta_fixture("fridge", &c, &e, &i);
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_COMPRESSION_SET, card.mode);
    ASSERT_EQ(ELASTA_ACTION_CLEAN_RESEAT, card.action);
    ASSERT(strstr(card.safe_tests, "paper") != 0);
    PASS();
}

TEST weatherstrip_recheck_interval_present(void) {
    ElastaComponent c; ElastaExposure e; ElastaInspection i; ElastaCard card;
    elasta_fixture("weatherstrip", &c, &e, &i);
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_COMPRESSION_SET, card.mode);
    ASSERT(card.monitor_days > 0);
    ASSERT(strstr(card.zone_map, "sun/UV") != 0);
    PASS();
}

TEST pressure_cooker_degradation_stops_use(void) {
    ElastaComponent c; ElastaExposure e; ElastaInspection i; ElastaCard card;
    elasta_fixture("pressure-cooker", &c, &e, &i);
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_HIGH_RISK_UNKNOWN, card.mode);
    ASSERT_EQ(ELASTA_ACTION_STOP_USE, card.action);
    ASSERT(strstr(card.warnings, "Stop using") != 0);
    PASS();
}

TEST washer_hose_swelling_replaces_before_use(void) {
    ElastaComponent c; ElastaExposure e; ElastaInspection i; ElastaCard card;
    elasta_fixture("washer", &c, &e, &i);
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_SWELLING, card.mode);
    ASSERT_EQ(ELASTA_ACTION_REPLACE_BEFORE_USE, card.action);
    PASS();
}

TEST lunchbox_swollen_food_contact_warns(void) {
    ElastaComponent c; ElastaExposure e; ElastaInspection i; ElastaCard card;
    elasta_fixture("lunchbox", &c, &e, &i);
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_SWELLING, card.mode);
    ASSERT(strstr(card.warnings, "food-contact") != 0);
    PASS();
}

TEST dirty_seated_seal_routes_to_clean_reseat(void) {
    ElastaComponent c = {0}; ElastaExposure e = {0}; ElastaInspection i = {0}; ElastaCard card;
    strcpy(c.name, "shower sweep"); strcpy(c.object_type, "sweep"); strcpy(c.room, "bathroom"); c.consequence = ELASTA_WATER_DAMAGE;
    i.residue = 1; i.twist_pinching = 1; e.water_humidity = 1;
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_SEATING_ERROR, card.mode);
    ASSERT_EQ(ELASTA_ACTION_CLEAN_RESEAT, card.action);
    PASS();
}

TEST consequence_parser_detects_water_and_highrisk(void) {
    ASSERT_EQ(ELASTA_WATER_DAMAGE, elasta_parse_consequence("water damage"));
    ASSERT_EQ(ELASTA_HIGH_RISK, elasta_parse_consequence("unknown pressurized gas"));
    ASSERT_EQ(ELASTA_SPOILAGE_COMFORT, elasta_parse_consequence("spoilage comfort"));
    PASS();
}

TEST normal_part_monitors_more_often_after_heat(void) {
    ElastaComponent c = {0}; ElastaExposure e = {0}; ElastaInspection i = {0}; ElastaCard card;
    strcpy(c.name, "rubber foot"); strcpy(c.object_type, "bumper"); strcpy(c.room, "drawer"); c.consequence = ELASTA_CONVENIENCE; e.heat = 1;
    elasta_analyze(&c, &e, &i, &card);
    ASSERT_EQ(ELASTA_MODE_NORMAL_MONITOR, card.mode);
    ASSERT_EQ(30, card.monitor_days);
    PASS();
}

TEST replacement_note_contains_core_fields(void) {
    ElastaComponent c; ElastaExposure e; ElastaInspection i; ElastaCard card;
    elasta_fixture("dry-bag", &c, &e, &i);
    elasta_analyze(&c, &e, &i, &card);
    ASSERT(strstr(card.note, "Replacement note") != 0);
    ASSERT(strstr(card.note, elasta_action_name(card.action)) != 0);
    PASS();
}

SUITE(elasta_suite) {
    RUN_TEST(fridge_flattening_becomes_compression_set);
    RUN_TEST(weatherstrip_recheck_interval_present);
    RUN_TEST(pressure_cooker_degradation_stops_use);
    RUN_TEST(washer_hose_swelling_replaces_before_use);
    RUN_TEST(lunchbox_swollen_food_contact_warns);
    RUN_TEST(dirty_seated_seal_routes_to_clean_reseat);
    RUN_TEST(consequence_parser_detects_water_and_highrisk);
    RUN_TEST(normal_part_monitors_more_often_after_heat);
    RUN_TEST(replacement_note_contains_core_fields);
}

GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
    GREATEST_MAIN_BEGIN();
    RUN_SUITE(elasta_suite);
    GREATEST_MAIN_END();
}
