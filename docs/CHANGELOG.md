# Changelog

All notable development changes to **anomaly//containment** are documented here. Entries are grouped by course milestone, with the most recent changes first.
## Week 4 / Milestone 4 - Unreleased

### Added

- Implemented persistent campaign save and load functionality through a dedicated SaveSystem module.
- Added serialization and restoration of facility resources, registered anomalies, personnel, facility upgrades, department construction, active missions, mission assignments, and restricted communications.
- Added campaign selection interface with New Game, Continue Game, and Exit options.
- Implemented automatic campaign saving after daily operations and before application shutdown.
- Added a hidden developer command for manually saving campaign progress.
- Implemented atomic save-file replacement using temporary files to reduce the risk of overwriting existing campaign data during unsuccessful saves.
- Added save-file validation and controlled handling of unsuccessful save and load operations.
- Introduced the C.H.A.O.S. Continuity Briefing, displaying restored facility resources, personnel, projects, missions, and communication activity.
- Added campaign reset authorization requiring explicit player confirmation before starting a replacement campaign.
- Added dedicated campaign restoration, timeline reset, and shutdown presentation with customized artwork and audio.
- Added institutional slogans throughout the facility interface to strengthen thematic consistency.
- Implemented automatic daily anomaly stabilization by available Containment Specialists.
- Implemented automatic daily personnel treatment by available Medical Officers.
- Added daily anomaly stability restoration, net anomaly stability changes, and personnel condition restoration to operational reporting.
### Changed

- Expanded the interactive C.H.A.O.S. Operations Guide to twelve pages, including institutional doctrines, authority, archival continuity, and director procedures.
- Improved campaign initialization, restoration, and shutdown transitions.
- Refined anomaly registry, maintenance, and artwork interfaces to display anomalies in ascending designation order without modifying their acquisition order.
- Improved department construction listings to distinguish completed, available, locked, and active construction projects.
- Refined department prerequisite displays to identify only outstanding requirements.
- Limited individual anomaly entries in emergency broadcasts to fifteen while preserving event effects across the entire eligible anomaly collection.
- Improved mission personnel assignment presentation and condensed staff listings.
- Restored amber highlighting and individual mission proficiency displays for Mission Specialists.
- Prioritized the lowest-stability anomaly during automatic containment maintenance.
- Prioritized the lowest-condition eligible employee during automatic medical treatment.
- Improved personnel name validation through whitespace trimming, length restrictions, and invalid-character detection.
- Maintained independent music and sound effect playback throughout campaign management and operational interfaces.
- Prioritized focused regression testing and live gameplay verification over unnecessary expansion of the automated testing framework.
### Fixed

- Corrected missing daily Containment Specialist contributions.
- Corrected missing daily Medical Officer contributions.
- Corrected incomplete reporting of specialized personnel contributions.
- Resolved repeated mission personnel listings and overlapping assignment interface output.
- Corrected campaign reset and continuity presentation positioning.
- Prevented unsuccessful save operations from triggering normal application shutdown.
- Added protection against duplicate mission reward processing following campaign restoration.
- Preserved personnel assignments and project progression across save and load operations.
- Prevented empty and whitespace-only personnel names during recruitment.
- Prevented personnel names containing save-file delimiters or embedded control characters.
- Addressed console layout concerns associated with excessively long personnel names and large anomaly collections.
### Testing and Verification

- Maintained successful compilation throughout persistence implementation and final gameplay refinements.
- Verified campaign serialization and restoration using populated facility data.
- Verified restoration of resources, anomalies, personnel, upgrade levels, active construction projects, mission states, personnel assignments, and restricted communications.
- Verified continued project and mission progression following campaign restoration.
- Verified mission reward processing and personnel release without duplicate rewards.
- Verified automatic saving after daily operations and application shutdown.
- Verified controlled save failure handling and successful saving after removing a temporary-file obstruction.
- Verified campaign selection, restoration briefing, and reset authorization interfaces.
- Verified automatic containment maintenance during extended live gameplay, including a recorded daily restoration of 28 stability points against 16 points of decay, resulting in a net improvement of 12 points.
- Verified Medical Officer integration through successful compilation and live operational reporting.
- Verified Mission Specialist highlighting and proficiency presentation with eighteen registered personnel.
- Verified rejection of invalid personnel name inputs.
- Continued extended campaign testing beyond 200 in-game days.
### Deferred / Future Development

- Expanded narrative progression and Project Continuity.
- Continuity Engine construction and anomaly-dependent technological development.
- Advanced anomaly research and intelligence investigations.
- Expanded restricted communications and narrative discovery systems.
- Additional facility infrastructure benefits and long-term gameplay balancing.
- Pagination for larger personnel assignment and anomaly artwork collections.
- Advanced save-file backup, recovery, and integrity verification.
- Additional post-course gameplay expansion and architectural refinement.
### Remaining Milestone Tasks

- Complete final application verification and capture submission screenshots.
- Update repository documentation and professional portfolio materials.
- Record the final project showcase video.
- Complete final development commits, GitHub issue documentation, and milestone pull request.
- Prepare and submit the completed course project.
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