#include "elasta.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(void) {
    printf("Elasta — elastomer aging and household seal triage (C CLI)\n\n");
    printf("Usage:\n");
    printf("  elasta fixtures\n");
    printf("  elasta analyze --fixture NAME [--json]\n");
    printf("  elasta analyze --name TEXT --type TEXT --room TEXT --consequence CLASS [flags] [--json]\n\n");
    printf("Fixtures: fridge, weatherstrip, washer, lunchbox, pressure-cooker, bike-tire, dry-bag\n");
    printf("Consequence: convenience, spoilage, water, high-risk\n");
    printf("Flags: --cracks --flattening --weak-contact --hardening --chalky --tacky --swelling --oily --residue --mold --twisted --missing --leak --abrasion\n");
    printf("Exposure flags: --heat --uv --ozone --oil --solvent --detergent --compressed --flexed --humid --folded --age-unknown\n");
}

static const char *next_arg(int *idx, int argc, char **argv, const char *flag) {
    if (*idx + 1 >= argc) { fprintf(stderr, "%s requires a value\n", flag); exit(2); }
    (*idx)++;
    return argv[*idx];
}

int main(int argc, char **argv) {
    if (argc < 2 || strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) { usage(); return 0; }
    if (strcmp(argv[1], "fixtures") == 0) {
        printf("fridge\nweatherstrip\nwasher\nlunchbox\npressure-cooker\nbike-tire\ndry-bag\n");
        return 0;
    }
    if (strcmp(argv[1], "analyze") != 0) { usage(); return 2; }

    ElastaComponent c = {0}; ElastaExposure e = {0}; ElastaInspection in = {0}; ElastaCard card;
    snprintf(c.name, sizeof(c.name), "%s", "custom seal");
    snprintf(c.object_type, sizeof(c.object_type), "%s", "flexible part");
    snprintf(c.room, sizeof(c.room), "%s", "home");
    snprintf(c.material_guess, sizeof(c.material_guess), "%s", "unknown elastomer");
    c.consequence = ELASTA_CONVENIENCE;
    int json = 0;

    for (int a = 2; a < argc; a++) {
        if (strcmp(argv[a], "--fixture") == 0) { elasta_fixture(next_arg(&a, argc, argv, "--fixture"), &c, &e, &in); }
        else if (strcmp(argv[a], "--name") == 0) snprintf(c.name, sizeof(c.name), "%s", next_arg(&a, argc, argv, "--name"));
        else if (strcmp(argv[a], "--type") == 0) snprintf(c.object_type, sizeof(c.object_type), "%s", next_arg(&a, argc, argv, "--type"));
        else if (strcmp(argv[a], "--room") == 0) snprintf(c.room, sizeof(c.room), "%s", next_arg(&a, argc, argv, "--room"));
        else if (strcmp(argv[a], "--material") == 0) snprintf(c.material_guess, sizeof(c.material_guess), "%s", next_arg(&a, argc, argv, "--material"));
        else if (strcmp(argv[a], "--consequence") == 0) { c.consequence = elasta_parse_consequence(next_arg(&a, argc, argv, "--consequence")); if (c.consequence == ELASTA_HIGH_RISK) c.high_risk_context = 1; }
        else if (strcmp(argv[a], "--json") == 0) json = 1;
        else if (strcmp(argv[a], "--cracks") == 0) in.cracks = 1;
        else if (strcmp(argv[a], "--flattening") == 0) in.flattening = 1;
        else if (strcmp(argv[a], "--weak-contact") == 0) in.weak_contact_test = 1;
        else if (strcmp(argv[a], "--hardening") == 0) in.hardening = 1;
        else if (strcmp(argv[a], "--chalky") == 0) in.chalkiness = 1;
        else if (strcmp(argv[a], "--tacky") == 0) in.tackiness = 1;
        else if (strcmp(argv[a], "--swelling") == 0) in.swelling = 1;
        else if (strcmp(argv[a], "--oily") == 0) in.oiliness = 1;
        else if (strcmp(argv[a], "--residue") == 0) in.residue = 1;
        else if (strcmp(argv[a], "--mold") == 0) in.mold = 1;
        else if (strcmp(argv[a], "--twisted") == 0) in.twist_pinching = 1;
        else if (strcmp(argv[a], "--missing") == 0) in.missing_section = 1;
        else if (strcmp(argv[a], "--leak") == 0) in.leak_observed = 1;
        else if (strcmp(argv[a], "--abrasion") == 0) in.abrasion = 1;
        else if (strcmp(argv[a], "--heat") == 0) e.heat = 1;
        else if (strcmp(argv[a], "--uv") == 0) e.uv = 1;
        else if (strcmp(argv[a], "--ozone") == 0) e.ozone_motor = 1;
        else if (strcmp(argv[a], "--oil") == 0) e.oil_grease = 1;
        else if (strcmp(argv[a], "--solvent") == 0) e.solvent_bleach = 1;
        else if (strcmp(argv[a], "--detergent") == 0) e.detergent = 1;
        else if (strcmp(argv[a], "--compressed") == 0) e.long_compression = 1;
        else if (strcmp(argv[a], "--flexed") == 0) e.repeated_flex = 1;
        else if (strcmp(argv[a], "--humid") == 0) e.water_humidity = 1;
        else if (strcmp(argv[a], "--folded") == 0) e.folded_storage = 1;
        else if (strcmp(argv[a], "--age-unknown") == 0) e.age_unknown = 1;
        else { fprintf(stderr, "unknown option: %s\n", argv[a]); return 2; }
    }

    elasta_analyze(&c, &e, &in, &card);
    elasta_print_card(&c, &card, json);
    return card.action == ELASTA_ACTION_STOP_USE ? 1 : 0;
}
