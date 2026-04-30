# Elasta

Elasta is a C command-line seal-health triage tool for household elastomers: refrigerator gaskets, O-rings, washer hoses, weatherstrips, food-container seals, tires, dry-bag lips, and other flexible parts that fail through compression set, swelling, embrittlement, tackiness, contamination, or seating errors.

It does **not** certify pressure vessels, gas systems, brakes, electrical insulation, medical devices, tires for roadworthiness, or structural waterproofing. High-risk or degraded parts are routed to stop-use, replacement, manufacturer instructions, landlord documentation, or professional service.

## Why it exists

Most household leak prevention starts after failure. Elasta translates elastomer aging and sealing mechanics into a practical checklist that helps ordinary people decide whether a part can be cleaned/re-seated, monitored, replaced soon, or stopped before the next high-demand use.

## Build

```sh
make
```

## Test

```sh
make test
```

The test suite covers fixture classifications for fridge gaskets, weatherstrips, pressure-cooker gaskets, washer hoses, lunchbox seals, dry bags, parser behavior, monitoring intervals, and replacement-note generation.

## Usage

```sh
./elasta --help
./elasta fixtures
./elasta analyze --fixture fridge
./elasta analyze --fixture pressure-cooker --json
./elasta analyze --name "old shower sweep" --type sweep --room bathroom \
  --consequence water --flattening --weak-contact --humid
```

## Example

```text
Elasta seal health card
=======================
Component : flattened refrigerator door gasket (door gasket, kitchen)
Consequence: spoilage-comfort
Mode      : compression-set
Action    : clean-reseat-retest
Confidence: 82%
Recheck   : 14 days

Why: Permanent flattening plus weak contact implies compression set or stress relaxation...
Safe tests: Clean the groove, reseat without stretching, run a paper/dollar-bill drag test...
Warnings : If contact remains weak after cleaning/reseat, replace rather than stacking tape...
Zones    : folded or compressed storage; humid bathroom/laundry zone;
```

## Implemented model

- `ElastaComponent`: part identity, object type, room, material guess, consequence class.
- `ElastaExposure`: heat, UV, ozone/motors, oils, solvents/bleach, detergent, long compression, repeated flex, humidity, folded storage, unknown age.
- `ElastaInspection`: cracks, flattening, weak contact, hardening, chalkiness, tackiness, swelling, oiliness, residue, mold, twist/pinch, missing section, leak observation, abrasion.
- Rule engine: deterministic conservative classification into compression set, swelling/compatibility, embrittlement, contamination, seating error, abrasion, high-risk unknown, or normal monitor.
- Outputs: human-readable cards and JSON summaries.

## Safety boundaries

Elasta only suggests safe observation, cleaning/re-seating, ordinary-use leak checks, and replacement documentation. It never recommends flame, boiling, solvents, oils, adhesives, pressure testing, electrical testing, disassembly of dangerous systems, or improvised sealants for degraded elastomers.

## Tournament slot

Built for the mandatory tournament slot: **C CLI**.
