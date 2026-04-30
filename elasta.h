#ifndef ELASTA_H
#define ELASTA_H

#ifdef __cplusplus
extern "C" {
#endif

#define ELASTA_TEXT 128

typedef enum {
    ELASTA_CONVENIENCE = 0,
    ELASTA_SPOILAGE_COMFORT,
    ELASTA_WATER_DAMAGE,
    ELASTA_HIGH_RISK
} ElastaConsequence;

typedef enum {
    ELASTA_MODE_NORMAL_MONITOR = 0,
    ELASTA_MODE_COMPRESSION_SET,
    ELASTA_MODE_STRESS_RELAXATION,
    ELASTA_MODE_SWELLING,
    ELASTA_MODE_EMBRITTLEMENT,
    ELASTA_MODE_CONTAMINATION,
    ELASTA_MODE_SEATING_ERROR,
    ELASTA_MODE_ABRASION,
    ELASTA_MODE_HIGH_RISK_UNKNOWN
} ElastaFailureMode;

typedef enum {
    ELASTA_ACTION_MONITOR = 0,
    ELASTA_ACTION_CLEAN_RESEAT,
    ELASTA_ACTION_REPLACE_SOON,
    ELASTA_ACTION_REPLACE_BEFORE_USE,
    ELASTA_ACTION_STOP_USE,
    ELASTA_ACTION_PROFESSIONAL
} ElastaAction;

typedef struct {
    char name[ELASTA_TEXT];
    char object_type[ELASTA_TEXT];
    char room[ELASTA_TEXT];
    char material_guess[ELASTA_TEXT];
    ElastaConsequence consequence;
    int high_risk_context;
} ElastaComponent;

typedef struct {
    int heat;
    int uv;
    int ozone_motor;
    int oil_grease;
    int solvent_bleach;
    int detergent;
    int long_compression;
    int repeated_flex;
    int water_humidity;
    int folded_storage;
    int age_unknown;
} ElastaExposure;

typedef struct {
    int cracks;
    int flattening;
    int weak_contact_test;
    int hardening;
    int chalkiness;
    int tackiness;
    int swelling;
    int oiliness;
    int discoloration;
    int residue;
    int mold;
    int twist_pinching;
    int missing_section;
    int leak_observed;
    int abrasion;
} ElastaInspection;

typedef struct {
    ElastaFailureMode mode;
    ElastaAction action;
    int confidence;
    int monitor_days;
    char rationale[512];
    char safe_tests[512];
    char warnings[512];
    char zone_map[512];
    char note[512];
} ElastaCard;

const char *elasta_consequence_name(ElastaConsequence c);
const char *elasta_failure_name(ElastaFailureMode m);
const char *elasta_action_name(ElastaAction a);
ElastaConsequence elasta_parse_consequence(const char *text);
void elasta_analyze(const ElastaComponent *component, const ElastaExposure *exposure, const ElastaInspection *inspection, ElastaCard *out);
void elasta_fixture(const char *fixture, ElastaComponent *component, ElastaExposure *exposure, ElastaInspection *inspection);
void elasta_print_card(const ElastaComponent *component, const ElastaCard *card, int json);

#ifdef __cplusplus
}
#endif

#endif
