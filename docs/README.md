# 🚀 Project & Portfolio 1

**Joshua Appleman**  
**anomaly//containment** | COS119 | C++ Console Application  
**Milestone 4 — Final Development & Delivery** | December 18, 2026

> Progress is temporary. Continuity is mandatory.  
> **The facility must persist.**

# COS119 | Project Stand-Up & Peer Feedback

- Student: Joshua Appleman
- Week: 4
- Generated: 2026-12-18T20:39:41.215Z

Discord links are student-provided participation references, not archived messages. Verify during the active term; links may expire.

## Peer response 1
- Message: https://discord.com/channels/446669518593327105/1581289916715892806/1583584395003175107

## Peer response 2
- Message: https://discord.com/channels/446669518593327105/1582180736302325862/1583574539517038714

## End-of-week stand-up
https://discord.com/channels/446669518593327105/1582058328220246216/1582082088230719700
## Project Overview

**anomaly//containment** is an original, atmospheric facility management simulation developed over four weeks for Project & Portfolio 1. The player assumes responsibility for an anomalous containment facility, balancing limited resources, maintaining containment, managing specialized personnel, constructing facility infrastructure, developing technology, and coordinating field operations.

The project combines an interactive Windows console interface with object-oriented C++ programming, interconnected gameplay systems, original narrative content, ASCII artwork, audio, and persistent campaign progression. It was developed using Visual Studio, Git, GitHub Issues, and milestone-based project planning.

The course build is a functional management simulation and a foundation for continued post-course development. Its advanced narrative campaign is not yet implemented.

## Development Links

- [GitHub repository](https://github.com/jaappleman/anomaly-containment)
- [GitHub Projects board](https://github.com/users/jaappleman/projects/1)
- [Development issues](https://github.com/jaappleman/anomaly-containment/issues)
- [Development pull requests](https://github.com/jaappleman/anomaly-containment/pulls)
- [Gameplay and validation screenshots](images/) 
- [Changelog](CHANGELOG.md)

## Core Gameplay

|System|Implemented functionality|
|---|---|
|Facility management|Operational days, government funding, credits, power, facility stability, and research points.|
|Anomaly containment|Master catalog of 101 anomaly entries, a separately maintained collected registry, stability monitoring, decay, manual and automatic maintenance, and ASCII artwork viewing.|
|Personnel management|Seven staff specializations, recruitment, generated skills, personnel condition, fatigue, medical treatment, assignments, and paginated roster navigation.|
|Facility development|Four upgrade tracks and ten permanent departments, construction prerequisites, personnel assignments, project progression, and operational benefits.|
|Technology development|Five anomaly technologies, research costs, Engineering Workshop prerequisite, Engineer assignments, simultaneous development, and unlocked passive effects.|
|Field operations|Standard and intelligence missions, personnel selection, mission progression, outcomes, rewards, and anomaly discovery from eligible discovery pools.|
|Randomized events|Ten operational events, contextual emergency broadcasts, and effects on facility resources and containment.|
|Restricted communications|An optional hidden interface, transmissions from AX000 and AX008, titled communications, read/unread notifications, archived messages, and classified records.|
|Daily operations|Compact resource and personnel summaries, construction activity, mission completion totals, and independently paginated mission results.|
|Campaign continuity|Persistent save/load, automatic saving, validated restoration, reset confirmation, continuity briefing, and protected shutdown.|
|User experience|Persistent two-panel console layout, standardized input validation and pagination, a twelve-page Operations Guide, themed presentation, and independent background music and sound effects.|

Restricted access hints are intentionally embedded in the in-game experience rather than explained here.

## Getting Started

### Requirements

- Windows
- Microsoft Visual Studio with the **Desktop development with C++** workload
- A C++ compiler supporting the features used by the solution, including C++17 inline constants
- The supplied project assets, including its audio files

### Build and Run

1. Clone or download the repository.
2. Open the Visual Studio solution.
3. Build the solution using **Build → Build Solution**.
4. Run the application from Visual Studio, preserving its expected working directory and accompanying assets.
5. Review the startup diagnostics, maximize the console window as prompted, and continue to campaign selection.
6. Start a new campaign or restore an existing continuity record.

The interactive C.H.A.O.S. Operations Guide introduces the facility's controls and management responsibilities. The main menu remains available throughout normal play, and contextual interfaces provide navigation, validation feedback, and return controls.

### Gameplay Flow

1. Inspect facility resources and registered anomalies.
2. Recruit personnel and maintain anomaly stability.
3. Construct upgrades and departments to unlock operational capabilities.
4. Develop technologies and coordinate standard or intelligence missions.
5. Advance the operational day to process facility activity.
6. Review the daily summary and any completed mission results.
7. Continue operations or shut down to preserve the campaign.

Automatic saving occurs after daily operations and before normal shutdown. Starting a replacement campaign requires explicit authorization.

## Software Architecture

The application uses a multi-file architecture with separate header and implementation files. Responsibilities are divided among gameplay models, facility management, catalogs, specialized interfaces, discovery services, persistence, presentation, and testing.

|Programming concept|Application|
|---|---|
|Classes and encapsulation|Classes represent facility state, anomalies, personnel, missions, technologies, and projects, with controlled operations for updating their state.|
|Inheritance and polymorphism|Specialized personnel derive from the shared `Staff` base class; construction projects share common project behavior.|
|Smart pointers and ownership|`std::unique_ptr` manages dynamically allocated staff and construction projects.|
|References and pointers|Management interfaces and discovery services operate on shared facility state; catalog lookups use non-owning pointers where appropriate.|
|Vectors and collections|Dynamic registries track anomalies, personnel, projects, missions, technologies, assignments, and operational records.|
|Separation of responsibilities|Gameplay processing is separated from player-facing interfaces, and master definitions are maintained separately from mutable campaign state.|
|Defensive programming|Input validation, resource bounds, prerequisite verification, duplicate-assignment protection, and state-restoration rules preserve valid gameplay state.|
|Regression testing|Focused automated tests, deterministic checks, scenario simulations, and live gameplay verification support incremental development.|

### Milestone 4 Design Improvements

- Centralized resource mutations through attributed adjustment functions, creating a daily transaction ledger and preserving opening and closing resource balances.
- Protected the daily recording lifecycle against premature finalization, repeated closing-state capture, and post-closing mutations.
- Centralized anomaly discovery and maintained independent master definitions and mutable facility records.
- Protected catalogs containing non-owning discovery pointers against accidental copy or move operations.
- Validated technology development and Engineer assignments, including atomic in-memory restoration of valid saved states.
- Reused shared navigation and pagination utilities to present large result collections without overflowing the right-hand panel.
- Separated narrative communication scheduling from message storage and display, supporting independent transmission sequences without new gameplay obligations.

## Final Testing and Validation

**Final reported regression run — December 18, 2026**

|Diagnostic metric|Result|
|---|--:|
|Automated tests passed|606|
|Automated tests failed|0|
|Deterministic checks|8,960|
|Scenario simulations|127,000|
|Total executions|136,566|

**Overall result: ALL TESTS PASSED**

The automated suite covers facility resources, anomaly stability, personnel, construction, technology development, discovery, missions, narrative communications, operational accounting, and restoration validation. Deterministic checks and scenario simulations are counted separately from the 606 automated test results.

Live gameplay verification complemented regression testing by exercising the console interface, mission pagination, communication notifications, technology development and unlocks, and actual campaign save/load behavior. The final startup diagnostics and continuity briefing demonstrated successful restoration of a developed campaign containing 18 registered anomalies, 35 personnel, active projects, field missions, and unread communications.

These results reflect the tested course build, not a guarantee that every future gameplay scenario is free of defects.

## Development Progression

|Milestone|Focus and accomplishments|
|---|---|
|Week 1 — Foundation|Established a functional console application, facility resources, anomaly stability, personnel, daily operations, input validation, and foundational testing.|
|Week 2 — System integration|Expanded staff specializations, construction, field operations, research, artwork, and the restricted interface; improved source organization and navigation.|
|Week 3 — Expansion and refactoring|Expanded the anomaly catalog, implemented mission discovery and randomized events, added emergency broadcasts and integrated audio, and improved reusable interface functionality.|
|Week 4 — Final development and delivery|Completed campaign persistence, operational resource accounting, technology development, intelligence operations, expanded communications, guide updates, usability refinements, and focused regression testing.|

Development was tracked using incremental commits, development branches, GitHub Issues, milestones, Pull Requests, and a project board. Historical weekly snapshots and stand-up records remain development evidence rather than current repository status reports.

## Feedback and Reflection

Instructor and peer feedback informed both implementation and scope decisions:

- Improved modular event processing and separated gameplay logic from presentation.
- Implemented automatic saving after daily operations and at shutdown rather than relying exclusively on manual exits.
- Improved emergency audio transitions while preserving the independent audio architecture.
- Prioritized reliable state restoration, maintainability, and focused regression testing as recommended in Milestone 3 instructor feedback.
- Introduced a startup skip option and refined input validation, consistent navigation, and interface usability based on earlier feedback.

This project strengthened my experience with object-oriented design, inheritance, polymorphism, memory ownership, dynamic data structures, system integration, debugging, version control, and incremental testing. One of the most valuable lessons was learning to balance ambitious feature development with a maintainable architecture and reliable delivery.

## Future Development

The following ideas are intentionally outside the course build:

- Expanded daily operations reports, detailed historical accounting, and additional report interfaces.
- Full Project Continuity campaign and the Continuity Engine, with anomaly-dependent objectives and branching narrative progression.
- Additional anomaly technologies, narrative discoveries, reactive events, and deeper facility progression.
- Data-driven anomaly, technology, mission, and communication definitions, with external ASCII artwork assets.
- Expanded save-file versioning, backup, recovery, and forward-compatible content validation.
- Additional accessibility, audio configuration, usability, and long-term gameplay balancing.

These items represent future development opportunities, not features claimed as completed in the submitted application.

---

**anomaly//containment** — Course project and continuing portfolio development.

_Every beginning is a continuation._