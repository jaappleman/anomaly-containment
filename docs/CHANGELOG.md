# Changelog

All notable development changes to **anomaly//containment** are documented here. Entries are grouped by course milestone, with the most recent changes first.

## Week 4 / Milestone 4 — Final Course Build (2026-12-18)

### Added
 
#### Campaign Persistence and Continuity

- Implemented persistent campaign save and load functionality through a dedicated SaveSystem module.
- Added serialization and validated restoration of facility resources, registered anomalies, personnel, facility upgrades, department construction, mission states, mission assignments, technology development and unlock states, Engineer assignments, and restricted communications.
- Added a campaign selection interface with New Game, Continue Game, and Exit options.
- Implemented automatic campaign saving after daily operations and before normal application shutdown.
- Added a hidden developer command for manually saving campaign progress.
- Implemented temporary-file-based save replacement and controlled handling of unsuccessful save and load operations.
- Introduced the C.H.A.O.S. Continuity Briefing, presenting restored facility resources, personnel, projects, missions, and communication activity.
- Added explicit campaign reset authorization before replacing an existing continuity record.
- Added dedicated campaign restoration, timeline reset, and shutdown presentations with customized artwork and audio.

#### Technology Development and Personnel

- Established an independent master technology catalog containing five anomaly technologies: Cardiac Reactor, Living Map, Wardstone, Viewing Casket, and Slow, steady Connection.
- Implemented the Engineer staff specialization and skill-based development contributions.
- Added Technology Management interfaces for the registry, development initiation, active projects, unlocked benefits, and technology artwork.
- Required completion of the Engineering Workshop and sufficient research points before beginning technology development.
- Added manual Engineer assignment, simultaneous development projects, and automatic personnel release following completion.
- Integrated the Advanced Development Division's additional development contribution.
- Implemented passive technology effects for power, facility stability, containment enhancement, research generation, and government funding.
- Applied newly unlocked technology benefits beginning on the following operational day.
- Implemented automatic anomaly stabilization by available Containment Specialists and automatic treatment by available Medical Officers.

#### Field Operations and Anomaly Discovery

- Added intelligence-classified missions and intelligence-exclusive anomaly discovery opportunities.
- Integrated standard and intelligence mission boards with their relevant operational prerequisites.
- Centralized anomaly discovery eligibility, candidate selection, acquisition, and outcome-dependent starting stability.
- Preserved independent master anomaly definitions and mutable facility-owned anomaly state.
- Added mission completion result caching and a dedicated paginated results viewer, maintaining bounded daily summary output even when numerous missions complete simultaneously.
- Applied consistent previous-page, next-page, and SPACE-to-return navigation in the mission results viewer.

#### Daily Operations and Resource Accounting

- Introduced a structured DailyOperationsRecord for consolidated daily facility activity.
- Captured opening and closing resource balances, operational totals, funding calculations, project activity, and continuity status.
- Centralized resource adjustments and attributed individual transactions to identifiable operational sources.
- Added a government funding breakdown and improved attribution of personnel, technology, department, and mission contributions.
- Established recording boundaries that reject premature finalization, repeated closing-state capture, and changes to the completed transaction ledger.
- Expanded anomaly stability accounting, including decay reductions, restoration, and final stability.
- Added net anomaly stability changes, personnel condition changes, project completion totals, and mission activity totals to compact reporting.
- Maintained a distinct operational summary rather than rendering an unbounded detailed report on the main facility screen.

#### Narrative and Presentation

- Expanded the AX000 and AX008 communication database to sixteen titled narrative transmissions.
- Added separate communication schedules with earliest-day requirements, read-message prerequisites, and applicable anomaly unlock conditions.
- Expanded restricted terminal options with classified records, diagnostic presentation, communication archives, and contextual notifications.
- Improved sender-specific notification behavior and persistent communication state.
- Expanded the interactive C.H.A.O.S. Operations Guide to twelve pages, including institutional doctrines, authority, archival continuity, technology development, field operations, and director procedures.
- Embedded a subtle acrostic clue in the Operations Guide to reward exploration of the hidden interface without explicitly exposing its access command in the documentation.
- Added institutional slogans and continuity-themed presentation throughout facility interfaces.

### Changed

- Improved campaign initialization, restoration, and shutdown transitions.
- Refined anomaly registry, maintenance, and artwork interfaces to display anomalies in ascending designation order without changing acquisition order.
- Improved department construction listings to distinguish completed, available, locked, and active projects.
- Refined department prerequisite displays to identify only outstanding requirements.
- Limited individual anomaly entries in emergency broadcasts to fifteen while preserving event consequences across the eligible anomaly collection.
- Condensed mission personnel listings and restored amber Mission Specialist highlighting and individual proficiency displays.
- Prioritized the lowest-stability anomaly during automatic containment maintenance.
- Prioritized the lowest-condition eligible employee during automatic medical treatment.
- Improved personnel name validation with trimming, length restrictions, and invalid-character detection.
- Reused standardized pagination and navigation utilities across operational interfaces.
- Separated master catalog definitions from facility-owned development state and protected catalogs containing non-owning pointers against accidental copying or moving.
- Maintained independent music and sound effect playback during campaign management and operations.
- Expanded targeted automated regression coverage while continuing live gameplay verification.

### Fixed

- Corrected missing daily Containment Specialist and Medical Officer contributions and incomplete reporting of specialized personnel activity.
- Resolved repeated mission personnel listings and overlapping assignment interface output.
- Corrected campaign reset and continuity presentation positioning.
- Prevented unsuccessful save operations from triggering normal application shutdown.
- Added protection against duplicate mission rewards and preserved assignment and progression state across campaign restoration.
- Rejected duplicate, invalid, unavailable, or incorrectly specialized technology personnel assignments.
- Prevented development from exceeding its required progress or modifying already unlocked technologies.
- Prevented invalid saved technology states and assignments from partially replacing the current registry.
- Protected daily operational recording from invalid closing and finalization calls.
- Preserved closing balances, transactions, and original continuity results after report finalization.
- Prevented large mission result collections from overflowing the right-hand panel.
- Rejected empty and whitespace-only personnel names, save-file delimiters, and embedded control characters.
- Addressed layout problems associated with excessive personnel-name lengths and large anomaly collections.
- Corrected restricted communication notification and navigation behavior.

### Testing and Verification

Final reported automated regression results (December 18, 2026):

|Diagnostic metric|Result|
|---|--:|
|Automated tests passed|606|
|Automated tests failed|0|
|Deterministic checks|8,960|
|Scenario simulations|127,000|
|Total executions|136,566|

**Overall result: ALL TESTS PASSED.**

- Verified campaign serialization and restoration with populated facility data, including active projects, mission assignments, technologies, and communications.
- Verified continued project and mission progression following restoration, personnel release, and protection against duplicate mission rewards.
- Verified automatic saving after daily operations and normal shutdown, as well as controlled save failure handling and recovery after removing a temporary-file obstruction.
- Verified campaign selection, restoration briefing, reset authorization, and invalid input handling.
- Verified automatic containment maintenance and medical treatment during live operational processing.
- Verified daily recording boundaries, transaction attribution, funding calculations, anomaly accounting, and preservation of finalized operational snapshots.
- Verified intelligence mission classification, discovery eligibility, pool integrity, and independent anomaly registration.
- Verified narrative communication schedules, delivery and read prerequisites, sender-specific notifications, archives, and save/load preservation.
- Verified simultaneous and staggered technology development, exact research deductions, all five technology unlocks, Engineer contributions and bonuses, personnel release, passive effects, and invalid saved-state rejection.
- Verified paginated mission results, standardized navigation, and bounded daily summary presentation in live gameplay.
- Maintained successful compilation during final development and confirmed the final diagnostic baseline at startup.
- Confirmed restoration of a developed campaign on operational Day 92, including 18 registered anomalies, 35 personnel, an active department project, two active field missions, and two unread communications.

### Deferred / Future Development

The following features are intentionally outside the final course build:

- A full historical daily operations report and additional detailed operational accounting interfaces. The compact summary and paginated mission results are implemented.
- Expanded Project Continuity campaign, Continuity Engine construction, anomaly-dependent objectives, branching narrative choices, and narrative-exclusive acquisition.
- Additional anomaly technologies and deeper anomaly research, beyond the five implemented technologies.
- Further intelligence mission and reactive event expansion, beyond the implemented intelligence operations and randomized events.
- Persistent achievement tracking and a separate player-profile system supporting lifetime and per-campaign progression.
- Expanded anomaly encyclopedia, detailed dossiers, and unlockable research information.
- Data-driven content definitions and external ASCII artwork assets, startup asset validation, and compatible save-file evolution.
- Additional personnel-assignment and artwork pagination refinements, accessibility, configurable audio controls, and long-term gameplay balancing.
- Advanced save-file backup, recovery, integrity verification, and additional controlled end-to-end regression comparisons.
- Potential graphical interface development and continued post-course architectural expansion.

### Release and Delivery

- Completed the planned course gameplay implementation and final automated regression baseline.
- Prepared the application for final documentation, repository synchronization, and academic submission.
- Updated documentation to distinguish implemented features from post-course development plans.

Repository publication, final course submission, and any release tag are separate delivery steps; this entry documents the verified course build rather than asserting that those steps have already occurred.

## Week 3 / Milestone 3 - 2026-12-11

### Added

- Centralized independent music and sound effect playback.
- Expanded master anomaly registry containing 101 entries.
- Mission-based anomaly discovery and acquisition.
- Outcome-dependent anomaly starting stability.
- Ten randomized operational events.
- Dedicated emergency broadcast interface.
- Nine-page interactive C.H.A.O.S. Operations Guide.
- Customized restricted terminal audio and presentation.

### Changed

- Improved Secret Console communications and message archives.
- Standardized menu navigation and pagination.
- Improved input validation and immediate menu exits.
- Refined personnel and anomaly registry interfaces.
- Improved daily operational reporting.
- Streamlined the active regression testing framework.
- Reduced duplicated audio and interface logic.

### Fixed

- Linker errors associated with code organization.
- Conflicting audio playback behavior.
- Redundant sound effects during interconnected operations.
- Console positioning and menu transition inconsistencies.
- Pagination and input validation issues.

### Testing

- 88 automated tests passed.
- Zero automated test failures.
- 6,000 scenario simulations completed.
- Live gameplay verification of newly integrated systems.

### Planned

- Persistent save and load functionality.
- Final gameplay integration and balancing.
- Final application testing and submission preparation.

## Week 2 / Milestone 2 (November 30 – December 6, 2026)

### Added

- Expanded staff specializations and personnel assignment systems.
- Added facility upgrade and department construction progression, including prerequisites and personnel release.
- Implemented Field Operations, mission selection, progression, outcomes, and rewards.
- Added anomaly research and research-point generation.
- Expanded restricted console communications, message archives, and secret anomaly access.
- Added anomaly artwork viewing and an independent artwork debug interface.
- Added compact daily operations summaries and audio feedback.

### Changed

- Simplified the original anomaly dossier system.
- Derived Mission Specialist proficiency from staff skill level.
- Refined right-panel output, condensed personnel listings, and paginated navigation.
- Improved source organization and separation of interface responsibilities.

### Verification

- Documented dependency-review checkpoint: 78 tests passed, zero failures, and 26,000 scenario simulations.
- Verified construction, mission lifecycle, and restricted communications through live gameplay.

### Fixed

- Corrected mission board navigation and misplaced mission assignment prompts.
- Corrected anomaly artwork ID formatting and display behavior.
- Corrected secret console notification and message archive behavior.
- Addressed compilation and linking issues encountered during source organization changes.

## Week 1 / Milestone 1 (November 2026)

### Added

- Established the C++ console application and persistent facility management menu.
- Implemented facility resources, daily progression, anomaly stability, and maintenance.
- Established class-based anomaly and staff management using vectors, pointers, and references.
- Added staff recruitment and specialized daily contributions.
- Created the atmospheric startup sequence and initial console presentation.

### Changed

- Established multi-file organization using header and implementation files.
- Introduced input validation and foundational automated diagnostics.

## Documentation and Instructor Feedback

- Created this dedicated changelog in response to instructor feedback.
- Prioritized stability, manageable scope, and completion of existing gameplay systems.
- Added keyboard skipping to the startup sequence during development.
- Follow-up: developer reported no remaining `cin.ignore(` occurrences in the solution and confirmed that the standalone Milestone 2 summary existed in a subfolder.
- Updated repository README for Milestone 3 and prepared a separate historical Project Progression Summary; repository publication of these documentation updates is not yet confirmed.