#define _GNU_SOURCE
#include "elasta.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static void copy_text(char *dst, size_t n, const char *src) {
    if (!dst || n == 0) return;
    snprintf(dst, n, "%s", src ? src : "");
}

static int contains_ci(const char *hay, const char *needle) {
    if (!hay || !needle || !*needle) return 0;
    size_t nl = strlen(needle);
    for (const char *p = hay; *p; p++) {
        size_t i = 0;
        while (i < nl && p[i] && tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i])) i++;
        if (i == nl) return 1;
    }
    return 0;
}

const char *elasta_consequence_name(ElastaConsequence c) {
    switch (c) {
        case ELASTA_CONVENIENCE: return "convenience";
        case ELASTA_SPOILAGE_COMFORT: return "spoilage-comfort";
        case ELASTA_WATER_DAMAGE: return "water-damage";
        case ELASTA_HIGH_RISK: return "high-risk";
        default: return "unknown";
    }
}

const char *elasta_failure_name(ElastaFailureMode m) {
    switch (m) {
        case ELASTA_MODE_NORMAL_MONITOR: return "normal-monitor";
        case ELASTA_MODE_COMPRESSION_SET: return "compression-set";
        case ELASTA_MODE_STRESS_RELAXATION: return "stress-relaxation";
        case ELASTA_MODE_SWELLING: return "swelling-compatibility";
        case ELASTA_MODE_EMBRITTLEMENT: return "embrittlement";
        case ELASTA_MODE_CONTAMINATION: return "contamination";
        case ELASTA_MODE_SEATING_ERROR: return "seating-error";
        case ELASTA_MODE_ABRASION: return "abrasion-wear";
        case ELASTA_MODE_HIGH_RISK_UNKNOWN: return "high-risk-unknown";
        default: return "unknown";
    }
}

const char *elasta_action_name(ElastaAction a) {
    switch (a) {
        case ELASTA_ACTION_MONITOR: return "monitor";
        case ELASTA_ACTION_CLEAN_RESEAT: return "clean-reseat-retest";
        case ELASTA_ACTION_REPLACE_SOON: return "replace-soon";
        case ELASTA_ACTION_REPLACE_BEFORE_USE: return "replace-before-next-high-demand-use";
        case ELASTA_ACTION_STOP_USE: return "stop-use";
        case ELASTA_ACTION_PROFESSIONAL: return "professional-service";
        default: return "unknown";
    }
}

ElastaConsequence elasta_parse_consequence(const char *text) {
    if (!text) return ELASTA_CONVENIENCE;
    if (contains_ci(text, "high") || contains_ci(text, "pressure") || contains_ci(text, "gas") || contains_ci(text, "brake") || contains_ci(text, "electrical") || contains_ci(text, "medical")) return ELASTA_HIGH_RISK;
    if (contains_ci(text, "water")) return ELASTA_WATER_DAMAGE;
    if (contains_ci(text, "spoil") || contains_ci(text, "comfort") || contains_ci(text, "odor") || contains_ci(text, "pest")) return ELASTA_SPOILAGE_COMFORT;
    return ELASTA_CONVENIENCE;
}

static int high_consequence(ElastaConsequence c) { return c == ELASTA_WATER_DAMAGE || c == ELASTA_HIGH_RISK; }
static int degraded(const ElastaInspection *i) {
    return i->cracks || i->missing_section || i->hardening || i->chalkiness || i->swelling || i->tackiness || i->flattening || i->weak_contact_test || i->leak_observed || i->abrasion;
}

static void build_zone_map(const ElastaExposure *e, char *out, size_t n) {
    char tmp[512] = "";
    if (e->uv) strncat(tmp, "sun/UV window or outdoor storage; ", sizeof(tmp)-strlen(tmp)-1);
    if (e->heat) strncat(tmp, "heat/dishwasher/oven-adjacent zone; ", sizeof(tmp)-strlen(tmp)-1);
    if (e->ozone_motor) strncat(tmp, "motor/ozone closet; ", sizeof(tmp)-strlen(tmp)-1);
    if (e->oil_grease) strncat(tmp, "oily sink/cooking contact; ", sizeof(tmp)-strlen(tmp)-1);
    if (e->solvent_bleach || e->detergent) strncat(tmp, "cleaner/detergent exposure; ", sizeof(tmp)-strlen(tmp)-1);
    if (e->folded_storage || e->long_compression) strncat(tmp, "folded or compressed storage; ", sizeof(tmp)-strlen(tmp)-1);
    if (e->water_humidity) strncat(tmp, "humid bathroom/laundry zone; ", sizeof(tmp)-strlen(tmp)-1);
    if (!*tmp) strncat(tmp, "no repeated stressor zone identified; ", sizeof(tmp)-strlen(tmp)-1);
    copy_text(out, n, tmp);
}

void elasta_analyze(const ElastaComponent *c, const ElastaExposure *e, const ElastaInspection *i, ElastaCard *out) {
    memset(out, 0, sizeof(*out));
    out->mode = ELASTA_MODE_NORMAL_MONITOR;
    out->action = ELASTA_ACTION_MONITOR;
    out->confidence = 58;
    out->monitor_days = e->heat || e->uv || e->ozone_motor ? 30 : 90;
    build_zone_map(e, out->zone_map, sizeof(out->zone_map));

    if (c->high_risk_context || c->consequence == ELASTA_HIGH_RISK) {
        out->mode = degraded(i) ? ELASTA_MODE_HIGH_RISK_UNKNOWN : ELASTA_MODE_NORMAL_MONITOR;
        out->action = degraded(i) ? ELASTA_ACTION_STOP_USE : ELASTA_ACTION_REPLACE_BEFORE_USE;
        out->confidence = degraded(i) ? 92 : 70;
        out->monitor_days = 0;
        copy_text(out->rationale, sizeof(out->rationale), "High-consequence or pressurized/gas/electrical/medical context: household tests cannot certify safety.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Only visual inspection, manufacturer instructions, and normal unpressurized observation; do not heat, pressurize, disassemble, or improvise sealants.");
        copy_text(out->warnings, sizeof(out->warnings), "Stop using degraded high-risk elastomers and replace or get professional service.");
    } else if (i->cracks || i->hardening || i->chalkiness || i->missing_section) {
        out->mode = ELASTA_MODE_EMBRITTLEMENT;
        out->action = high_consequence(c->consequence) ? ELASTA_ACTION_REPLACE_BEFORE_USE : ELASTA_ACTION_REPLACE_SOON;
        out->confidence = 88;
        out->monitor_days = 0;
        copy_text(out->rationale, sizeof(out->rationale), "Cracks, chalkiness, hard edges, or missing sections indicate embrittlement and lost elastic recovery.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Visual comparison to a spare, gentle bend only if failure consequence is low, and photo/time log.");
        copy_text(out->warnings, sizeof(out->warnings), "Do not use oils, heat, flame, solvents, or adhesives to rejuvenate aged rubber.");
    } else if (i->swelling || i->tackiness || i->oiliness) {
        out->mode = ELASTA_MODE_SWELLING;
        out->action = c->consequence == ELASTA_CONVENIENCE ? ELASTA_ACTION_REPLACE_SOON : ELASTA_ACTION_REPLACE_BEFORE_USE;
        out->confidence = 86;
        out->monitor_days = 0;
        copy_text(out->rationale, sizeof(out->rationale), "Swelling, tackiness, oiliness, or strong chemical odor suggests plasticizer migration or material incompatibility.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Stop chemical exposure, rinse only with manufacturer-safe mild soap if allowed, compare with an unused spare, and document odor/tackiness.");
        copy_text(out->warnings, sizeof(out->warnings), "Retire food-contact seals with persistent odor, tack, swelling, or unknown chemical exposure.");
    } else if ((i->flattening && i->weak_contact_test) || (i->flattening && e->long_compression)) {
        out->mode = ELASTA_MODE_COMPRESSION_SET;
        out->action = high_consequence(c->consequence) || i->leak_observed ? ELASTA_ACTION_REPLACE_SOON : ELASTA_ACTION_CLEAN_RESEAT;
        out->confidence = 82;
        out->monitor_days = out->action == ELASTA_ACTION_CLEAN_RESEAT ? 14 : 0;
        copy_text(out->rationale, sizeof(out->rationale), "Permanent flattening plus weak contact implies compression set or stress relaxation: the seal is present but no longer filling the gap.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Clean the groove, reseat without stretching, run a paper/dollar-bill drag test, then recheck after normal use.");
        copy_text(out->warnings, sizeof(out->warnings), "If contact remains weak after cleaning/reseat, replace rather than stacking tape or forcing the latch.");
    } else if (i->twist_pinching || i->residue || i->mold) {
        out->mode = i->twist_pinching ? ELASTA_MODE_SEATING_ERROR : ELASTA_MODE_CONTAMINATION;
        out->action = ELASTA_ACTION_CLEAN_RESEAT;
        out->confidence = 78;
        out->monitor_days = 14;
        copy_text(out->rationale, sizeof(out->rationale), "Material looks potentially serviceable, but seating, debris, residue, or mold can create a leak path.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Clean with mild compatible soap, dry fully, check groove seating, and repeat normal-use leak/contact observation.");
        copy_text(out->warnings, sizeof(out->warnings), "Avoid bleach/solvent escalation unless manufacturer guidance permits it for the material.");
    } else if (i->abrasion || i->leak_observed) {
        out->mode = ELASTA_MODE_ABRASION;
        out->action = high_consequence(c->consequence) ? ELASTA_ACTION_REPLACE_BEFORE_USE : ELASTA_ACTION_REPLACE_SOON;
        out->confidence = 74;
        out->monitor_days = 0;
        copy_text(out->rationale, sizeof(out->rationale), "Wear, thinning, or observed leakage means contact pressure may be unreliable even without visible cracking.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Normal-use leak observation only; record photo and dimensions for replacement.");
        copy_text(out->warnings, sizeof(out->warnings), "Do not increase load or pressure to test a worn seal.");
    } else {
        out->mode = ELASTA_MODE_NORMAL_MONITOR;
        out->action = ELASTA_ACTION_MONITOR;
        out->confidence = 65;
        copy_text(out->rationale, sizeof(out->rationale), "No decisive degradation signs found; exposure history sets the next inspection interval.");
        copy_text(out->safe_tests, sizeof(out->safe_tests), "Gentle rebound check, visual seating check, photo/time log, and ordinary-use observation.");
        copy_text(out->warnings, sizeof(out->warnings), "Monitor more often after heat, UV, ozone, oils, bleach/solvents, humidity, or long compression.");
    }

    snprintf(out->note, sizeof(out->note), "Replacement note: %.60s (%.40s, %.40s) — mode=%s, consequence=%s, action=%s. Verify dimensions manually; include photos and symptom history.",
             c->name, c->object_type, c->room, elasta_failure_name(out->mode), elasta_consequence_name(c->consequence), elasta_action_name(out->action));
}

void elasta_fixture(const char *fixture, ElastaComponent *c, ElastaExposure *e, ElastaInspection *i) {
    memset(c, 0, sizeof(*c)); memset(e, 0, sizeof(*e)); memset(i, 0, sizeof(*i));
    copy_text(c->material_guess, sizeof(c->material_guess), "unknown elastomer");
    c->consequence = ELASTA_CONVENIENCE;
    if (!fixture) fixture = "fridge";
    if (contains_ci(fixture, "pressure")) {
        copy_text(c->name, sizeof(c->name), "old pressure-cooker gasket"); copy_text(c->object_type, sizeof(c->object_type), "pressure gasket"); copy_text(c->room, sizeof(c->room), "kitchen"); c->consequence=ELASTA_HIGH_RISK; c->high_risk_context=1; i->cracks=1; i->hardening=1; e->heat=1; e->age_unknown=1;
    } else if (contains_ci(fixture, "washer")) {
        copy_text(c->name, sizeof(c->name), "bulging washer hose"); copy_text(c->object_type, sizeof(c->object_type), "hose"); copy_text(c->room, sizeof(c->room), "laundry"); c->consequence=ELASTA_WATER_DAMAGE; i->swelling=1; i->leak_observed=1; e->water_humidity=1; e->detergent=1;
    } else if (contains_ci(fixture, "lunch") || contains_ci(fixture, "food")) {
        copy_text(c->name, sizeof(c->name), "oily lunchbox lid seal"); copy_text(c->object_type, sizeof(c->object_type), "food container seal"); copy_text(c->room, sizeof(c->room), "kitchen"); c->consequence=ELASTA_SPOILAGE_COMFORT; i->tackiness=1; i->swelling=1; i->oiliness=1; e->oil_grease=1; e->heat=1;
    } else if (contains_ci(fixture, "window") || contains_ci(fixture, "weather")) {
        copy_text(c->name, sizeof(c->name), "flattened window weatherstrip"); copy_text(c->object_type, sizeof(c->object_type), "weatherstrip"); copy_text(c->room, sizeof(c->room), "bedroom"); c->consequence=ELASTA_SPOILAGE_COMFORT; i->flattening=1; i->weak_contact_test=1; e->uv=1; e->long_compression=1;
    } else if (contains_ci(fixture, "tire") || contains_ci(fixture, "bike")) {
        copy_text(c->name, sizeof(c->name), "checked bike tire sidewall"); copy_text(c->object_type, sizeof(c->object_type), "tire sidewall"); copy_text(c->room, sizeof(c->room), "garage"); c->consequence=ELASTA_HIGH_RISK; c->high_risk_context=1; i->cracks=1; i->chalkiness=1; e->uv=1;
    } else if (contains_ci(fixture, "dry")) {
        copy_text(c->name, sizeof(c->name), "tacky camping dry bag seal"); copy_text(c->object_type, sizeof(c->object_type), "dry bag seal"); copy_text(c->room, sizeof(c->room), "camping bin"); c->consequence=ELASTA_WATER_DAMAGE; i->tackiness=1; e->heat=1; e->folded_storage=1;
    } else {
        copy_text(c->name, sizeof(c->name), "flattened refrigerator door gasket"); copy_text(c->object_type, sizeof(c->object_type), "door gasket"); copy_text(c->room, sizeof(c->room), "kitchen"); copy_text(c->material_guess, sizeof(c->material_guess), "magnetic PVC gasket"); c->consequence=ELASTA_SPOILAGE_COMFORT; i->flattening=1; i->weak_contact_test=1; i->residue=1; e->long_compression=1; e->water_humidity=1;
    }
}

static void json_escape(const char *s) {
    for (; s && *s; s++) {
        if (*s == '"' || *s == '\\') putchar('\\'), putchar(*s);
        else if (*s == '\n') printf("\\n");
        else putchar(*s);
    }
}

void elasta_print_card(const ElastaComponent *c, const ElastaCard *card, int json) {
    if (json) {
        printf("{\n  \"component\": \""); json_escape(c->name); printf("\",\n");
        printf("  \"object_type\": \""); json_escape(c->object_type); printf("\",\n");
        printf("  \"consequence\": \"%s\",\n", elasta_consequence_name(c->consequence));
        printf("  \"failure_mode\": \"%s\",\n", elasta_failure_name(card->mode));
        printf("  \"action\": \"%s\",\n", elasta_action_name(card->action));
        printf("  \"confidence\": %d,\n  \"monitor_days\": %d,\n", card->confidence, card->monitor_days);
        printf("  \"rationale\": \""); json_escape(card->rationale); printf("\",\n");
        printf("  \"safe_tests\": \""); json_escape(card->safe_tests); printf("\",\n");
        printf("  \"warnings\": \""); json_escape(card->warnings); printf("\"\n}\n");
        return;
    }
    printf("Elasta seal health card\n");
    printf("=======================\n");
    printf("Component : %s (%s, %s)\n", c->name, c->object_type, c->room);
    printf("Consequence: %s\n", elasta_consequence_name(c->consequence));
    printf("Mode      : %s\n", elasta_failure_name(card->mode));
    printf("Action    : %s\n", elasta_action_name(card->action));
    printf("Confidence: %d%%\n", card->confidence);
    if (card->monitor_days > 0) printf("Recheck   : %d days\n", card->monitor_days);
    printf("\nWhy: %s\n", card->rationale);
    printf("Safe tests: %s\n", card->safe_tests);
    printf("Warnings : %s\n", card->warnings);
    printf("Zones    : %s\n", card->zone_map);
    printf("\n%s\n", card->note);
}
