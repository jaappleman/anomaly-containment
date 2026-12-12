# Anomaly//Containment: Project Progression Summary

> **Project type:** C++ text-based facility management and simulation game  
> **Status:** Active development  
> **Current milestone:** Milestone 2  
> **Last updated:** December 6, 2026  
> **Purpose of this document:** A living record of the project's development, implemented systems, architecture, mechanics, testing, refactoring, technical decisions, and outstanding work.

---

## 1. Project Overview

**Anomaly//Containment** is a text-based facility management and simulation game in which the player assumes responsibility for operating a facility dedicated to the discovery, research, and containment of anomalous entities.

The player must maintain facility resources, recruit and manage specialized personnel, preserve containment stability, conduct anomaly research, improve infrastructure, construct departments, and deploy personnel on field operations.

The project combines strategic resource management, interconnected simulation mechanics, environmental storytelling, hidden discoveries, and narrative progression within a persistent console-based interface.

Originally developed as a foundational C++ console game, Anomaly//Containment has evolved into a modular management simulation featuring multiple interacting gameplay systems, object-oriented architecture, dynamically managed objects, automated regression testing, and systematic software refactoring.

### Core gameplay loop and goals

- Manage facility resources, including credits, power, and research points.
    
- Maintain facility stability and anomaly containment.
    
- Recruit, manage, and assign specialized personnel.
    
- Research anomalous entities and reveal restricted information.
    
- Discover and register additional anomalies.
    
- Upgrade facility infrastructure and operational capabilities.
    
- Construct departments with prerequisites, staffing requirements, costs, and construction durations.
    
- Deploy personnel on field missions.
    
- Manage mission progression, outcomes, and rewards.
    
- Advance time and process daily facility operations.
    
- Investigate hidden communications and restricted archives.
    
- Balance immediate operational requirements against long-term facility development.
    

### Development philosophy

The project is being developed through incremental implementation, controlled testing, and systematic architectural improvement.

Development priorities include:

- Clear separation of responsibilities.
    
- Modular and maintainable source code.
    
- Reliable interaction between gameplay systems.
    
- Appropriate object ownership and memory management.
    
- Consistent input validation.
    
- Regression testing following implementation changes.
    
- Documentation of technical decisions and unresolved findings.
    
- Preservation of existing functionality during refactoring.
    

---

## 2. Major Systems Implemented

### Facility management

The `Facility` class serves as the central gameplay management layer. It maintains facility state and coordinates interactions between the major simulation systems.

Its responsibilities include:

- Current day and day progression.
    
- Credits and power management.
    
- Government funding calculations.
    
- Facility stability.
    
- Research points.
    
- Anomaly registration and containment.
    
- Staff recruitment and roster management.
    
- Personnel availability and assignments.
    
- Facility upgrade levels.
    
- Department construction and completion.
    
- Active facility projects.
    
- Anomaly research progression.
    
- Mission assignments and progression.
    
- Mission completion and reward processing.
    
- Daily operational reporting.
    

### Recorded starting facility configuration

|Resource|Starting value|
|---|---|
|Current Day|1|
|Credits|1,500|
|Power|100|
|Facility Stability|100%|
|Research Points|0|
|Registered Staff|0|
|Facility Upgrade Levels|0|
|Completed Departments|0|

A more recent recorded initialization checkpoint includes two starter anomalies:

|ID|Anomaly|Initial Stability|
|---|---|---|
|AX001|Whispering Archive|45%|
|AX002|Forgotten Signal|10%|

The starter anomaly configuration has changed during development. Earlier configurations remain historical records and should not be treated as the current authoritative configuration without source verification.

### Anomaly management and containment

The anomaly management system maintains registered anomalous entities, permanent identifiers, containment stability, descriptive information, and maintenance operations.

Implemented functionality includes:

- Permanent AX-series anomaly identifiers.
    
- Anomaly registration and lookup.
    
- Anomaly descriptions and identifying information.
    
- Stability tracking.
    
- Stability range validation and clamping.
    
- Daily anomaly stability decay.
    
- Containment status classification.
    
- Resource-based maintenance operations.
    
- Validation of invalid anomaly selections.
    
- Preservation of resources when maintenance requests are rejected.
    
- Integration with government funding.
    
- Integration with anomaly research.
    
- Registration of newly discovered anomalies.
    
- Anomaly artwork viewing.
    

### Anomaly stability classification

|Stability Range|Classification|
|---|---|
|70–100%|Stable|
|31–69%|Unstable|
|0–30%|Critical|

Anomaly stability influences the facility's operational condition and government funding, establishing a direct relationship between containment performance and economic sustainability.

### Dossier and archive research [REMOVED/POSTPONED]

The dossier system provides access to information concerning registered anomalies.

Information can be progressively revealed through research, encouraging players to investigate anomalies rather than immediately receiving all available information.

Implemented behavior includes:

- Anomaly-specific dossiers. 
    
- Hidden and unrevealed information sections.
    
- Research-based information unlocking.
    
- Persistent dossier titles and footers.
    
- Anomaly artwork integration.
    
- Archive navigation.
    
- Research point requirements.
    
- Research progression and completion.
    
- Research reward processing.
    

Research categories include:

|Research Category|Purpose|
|---|---|
|Dossier|Reveals additional anomaly information.|
|Facility Benefit|Provides benefits associated with facility operations.|
|Anomaly Power|Represents research into anomalous properties and capabilities.|

The research framework is operational, although additional rewards, gameplay effects, and anomaly-specific research content remain areas of continued development.

Synchronization between newly discovered anomalies and available archive entries remains an integration verification item.

### Staff management

The staff management system supports personnel recruitment, specialization, condition, availability, assignment, and operational contributions.

Implemented functionality includes:

- Staff recruitment.
    
- Hiring costs.
    
- Permanent personnel identifiers.
    
- Personnel names and skill levels.
    
- Personnel condition tracking.
    
- Specialized staff behavior.
    
- Daily staff contributions.
    
- Staff roster display.
    
- Personnel availability tracking.
    
- Facility upgrade assignments.
    
- Department construction assignments.
    
- Field mission assignments.
    
- Personnel release following project completion.
    
- Prevention of conflicting assignments.
    
- Prevention of invalid personnel dismissal.
    

### Personnel specializations

|Specialization|Hiring Cost|Primary Responsibility|
|---|---|---|
|Researcher|200|Generates research points.|
|Technician|150|Supports facility power production.|
|Containment Specialist|200|Improves anomaly containment stability.|
|Security Officer|200|Supports facility stability.|
|Medical Officer|250|Restores personnel condition.|
|Mission Specialist|300|Supports field mission performance.|

The `Staff` class provides the common foundation for specialized personnel classes.

Specialized behavior is implemented through inheritance and polymorphism, allowing personnel to perform different duties while being managed through a common staff collection.

An Engineer specialization remains a planned development possibility.

### Personnel assignment management

Personnel availability is shared across multiple gameplay systems.

A staff member assigned to one operation cannot simultaneously participate in another incompatible assignment.

Assignment tracking currently includes:

- Facility upgrades.
    
- Department construction.
    
- Field operations.
    

Completed projects release assigned personnel back into the available staff pool.

Personnel assignment interfaces have also been improved to provide condensed, single-line staff listings containing relevant selection information.

### Research and progression

The research system supports the generation, expenditure, and application of research points.

Implemented functionality includes:

- Research point generation through personnel contributions.
    
- Research point tracking.
    
- Research requirement validation.
    
- Anomaly research registration.
    
- Research project progression.
    
- Research completion.
    
- Dossier information unlocking.
    
- Research reward processing.
    
- Integration with daily facility operations.
    

Additional research benefits and technology development remain planned areas of expansion.

### Facility upgrades

Facility upgrades improve operational capabilities through timed construction projects.

Each upgrade category supports three levels of progression.

|Upgrade|Base Credit Cost|Staff Required|Base Construction Time|Maximum Level|
|---|---|---|---|---|
|Power Infrastructure|300|2|3 days|3|
|Containment Systems|350|2|4 days|3|
|Facility Expansion|500|3|5 days|3|
|Research Laboratories|400|2|4 days|3|

Implemented functionality includes:

- Four upgrade categories.
    
- Twelve total available upgrade levels.
    
- Resource requirement validation.
    
- Personnel requirement validation.
    
- Concurrent project management.
    
- Prevention of duplicate active upgrade requests.
    
- Target upgrade level tracking.
    
- Construction duration tracking.
    
- Daily project progression.
    
- Permanent upgrade level progression.
    
- Maximum upgrade level enforcement.
    
- Personnel release following completion.
    
- Invalid project request handling.
    

Live gameplay testing has verified upgrade construction, target-level progression, staff assignment, completion, and personnel release.

### Facility department construction

The department construction system allows the player to expand the facility through specialized infrastructure projects.

Departments have individual costs, staffing requirements, construction durations, and prerequisite conditions.

|Department|Credit Cost|Staff|Construction Time|Prerequisites|
|---|---|---|---|---|
|Operations Center|400|2|3 days|None|
|Research Laboratory|450|2|4 days|None|
|Engineering Workshop|500|2|4 days|Research Laboratory|
|Personnel Quarters|600|3|5 days|None|
|Medical Wing|700|2|5 days|Personnel Quarters|
|Secure Storage|500|2|4 days|Operations Center|
|Containment Monitoring|800|3|6 days|Research Laboratory|
|Intelligence Division|900|2|6 days|Operations Center|
|Advanced Development Division|1,200|3|7 days|Engineering Workshop and Containment Monitoring|
|Facility Expansion|1,500|4|8 days|Intelligence Division and Advanced Development Division|

Implemented functionality includes:

- Ten department construction projects.
    
- Department prerequisite validation.
    
- Credit requirement validation.
    
- Personnel requirement validation.
    
- Staff assignment.
    
- Timed construction progression.
    
- Concurrent project management.
    
- Department completion tracking.
    
- Personnel release following completion.
    
- Prevention of duplicate construction.
    
- Department-based progression gates.
    

Completed departments are displayed using a condensed presentation to reduce unnecessary console output.

The Operations Center serves as the confirmed progression gate for Field Operations.

Additional department-specific gameplay benefits and expansion opportunities remain areas of future development.

### Field Operations and missions

Field Operations allows the player to deploy personnel on missions outside the facility.

The system has progressed from mission selection and assignment into an operational mission lifecycle.

The current documented mission database contains 20 missions distributed across four Mission Board pages, with five missions displayed per page.

Implemented functionality includes:

- Operations Center access requirement.
    
- Field Operations menu.
    
- Paginated Mission Board.
    
- Active Missions interface.
    
- Mission selection by permanent identifier.
    
- Mission descriptions and locations.
    
- Mission difficulty levels.
    
- Personnel requirements.
    
- Mission duration.
    
- Credit and research rewards.
    
- Personnel assignment.
    
- Mission Specialist integration.
    
- Prevention of conflicting staff assignments.
    
- Mission deployment.
    
- Daily mission progression.
    
- Mission completion.
    
- Mission outcome processing.
    
- Reward distribution.
    
- Personnel release.
    

### Recorded mission examples

|Mission|Staff Required|Duration|Credit Reward|Research Reward|Difficulty|
|---|---|---|---|---|---|
|Echoes of the Past|2|3 days|250|40|2|
|Silent Observatory|2|4 days|350|60|3|
|Lost Research Logs|3|5 days|500|100|4|

### Mission outcomes

The mission system supports multiple possible completion outcomes.

|Outcome|Reward Behavior|
|---|---|
|Success|Full mission rewards.|
|Partial Success|Reduced mission rewards.|
|Failure|No mission rewards.|
|Critical Failure|No mission rewards.|

Live gameplay testing has demonstrated successful, partially successful, and failed mission outcomes.

Mission proficiency currently contributes to mission outcome determination through Mission Specialist personnel.

A planned refinement will derive Mission Specialist proficiency directly from personnel skill level rather than maintaining an independently entered proficiency value.

### Mission data and assignment architecture

The `Mission` class represents mission definitions and runtime progression state.

Its responsibilities include:

- Mission identifier.
    
- Mission name.
    
- Mission description.
    
- Mission location.
    
- Required personnel.
    
- Mission duration.
    
- Credit rewards.
    
- Research rewards.
    
- Difficulty.
    
- Remaining duration.
    
- Active status.
    
- Completion status.
    
- Mission outcome.
    
- Mission lifecycle operations.
    

The `MissionDatabase` component maintains registered mission definitions and provides access to the mission catalog.

The `MissionAssignment` structure stores:

- Mission ID.
    
- Assigned personnel IDs.
    

Mission assignments are stored as value-based records because they do not require polymorphic ownership.

### Government funding and day advancement

Government funding is calculated using registered anomaly stability rather than relying exclusively on a fixed daily payment.

This establishes an economic relationship between anomaly containment and facility income.

A recorded starting configuration with anomaly stability values of 45% and 10% produces government funding of 55 credits per day.

Funding changes as anomaly stability changes.

Daily facility operations include:

1. Advance the current day.
    
2. Calculate and receive government funding.
    
3. Process daily power consumption.
    
4. Process anomaly stability decay.
    
5. Monitor anomaly stability.
    
6. Process personnel contributions.
    
7. Advance facility upgrade projects.
    
8. Advance anomaly research.
    
9. Advance department construction.
    
10. Advance active field missions.
    
11. Process completed missions.
    
12. Generate daily operational reporting.
    

### Daily Operations Report

The Daily Operations Report provides detailed information about the facility's daily simulation processes.

Recorded report categories include:

- Government funding.
    
- Resource changes.
    
- Anomaly stability monitoring.
    
- Personnel contributions.
    
- Facility upgrade progression.
    
- Department construction progression.
    
- Research progression.
    
- Mission progression and completion processing.
    

A compact Daily Operations Summary has also been implemented to display essential information without overwhelming the persistent facility interface.

The compact summary includes resource changes and relevant facility totals.

Future refinements will expand completion notifications for upgrades, departments, missions, anomaly research, and technology development as appropriate.

### Secret Console and narrative communications

A hidden Secret Console has been implemented to support narrative progression and restricted content.

The console is accessed through a hidden command rather than through ordinary menu navigation.

Implemented functionality includes:

- Hidden console access.
    
- System diagnostics interface.
    
- Incoming communications.
    
- Message archives.
    
- Read and unread message tracking.
    
- Conditional message delivery.
    
- Narrative progression based on previous interactions.
    
- Main menu communication notifications.
    
- Color-coded communication indicators.
    
- Return to the facility management interface.
    

Narrative communications currently involve AX000 and AX008.

Message delivery is controlled through progression conditions, including previous console access, prior message interactions, and anomaly discovery.

Incoming Communications displays unread messages, while the Message Archive maintains previously read communications.

The system has been live tested for message delivery, notification behavior, message reading, and archive access.

### Hidden anomaly discovery

The anomaly discovery framework supports registering additional anomalies beyond the initial facility configuration.

A restricted discovery mechanism has been implemented for AX008, Asphodel.

The discovery process includes:

- Hidden command recognition.
    
- Restricted archive presentation.
    
- Anomaly registration.
    
- Anomaly artwork presentation.
    
- Unlock-state tracking.
    
- Narrative communication integration.
    

The exact discovery commands are intentionally omitted from general project documentation to preserve the intended player experience.

### Anomaly artwork and development tools

Anomaly artwork is incorporated into the console presentation.

Implemented features include:

- Anomaly-specific ASCII artwork.
    
- Collected anomaly artwork viewer.
    
- Restricted anomaly discovery presentations.
    
- Startup artwork and title presentation.
    
- Color-coded console output.
    
- Dedicated Artwork Debug Console.
    

The Artwork Debug Console provides a development-oriented interface for inspecting anomaly artwork independently of normal gameplay progression.

---

## 3. Classes and Architecture

The following inventory represents documented gameplay classes, supporting components, and data structures.

It is not intended to replace an authoritative source-tree inventory.

### Core gameplay classes

|Class|Responsibility|
|---|---|
|`Game`|Manages the main game loop, player interaction, menus, interface presentation, and gameplay coordination.|
|`Facility`|Maintains facility resources, personnel, anomalies, research, projects, and daily operations.|
|`Anomaly`|Represents an anomalous entity, its identity, description, and containment stability.|
|`Staff`|Provides the common personnel foundation and specialized duty interface.|
|`FacilityProject`|Provides the common foundation for timed facility projects.|
|`FacilityUpgrade`|Represents infrastructure upgrade projects.|
|`FacilityDepartmentProject`|Represents department construction projects.|
|`AnomalyResearch`|Represents anomaly-related research projects and progression.|
|`Mission`|Represents mission definitions, requirements, progression, and outcomes.|
|`MissionDatabase`|Maintains the registered mission catalog.|
|`AX000MessageDatabase`|Supports narrative communications and message records.|

### Personnel specialization classes

The personnel system includes the following documented specializations:

- `Researcher`
    
- `Technician`
    
- `ContainmentSpecialist`
    
- `SecurityOfficer`
    
- `MedicalOfficer`
    
- `MissionSpecialist`
    

The specialized personnel classes inherit common behavior and data from `Staff` while providing individual duty implementations.

An Engineer specialization remains planned rather than confirmed as implemented.

### Interface and supporting components

|Component|Responsibility|Status|
|---|---|---|
|`Game` interface functions|Menu navigation and persistent console presentation.|Implemented|
|`StartupSequence`|Startup presentation and initialization sequence.|Implemented|
|`ArtworkDebugConsole`|Development-oriented anomaly artwork inspection.|Implemented|
|`Helper`|Shared console operations, formatting, and utility functions.|Implemented|
|`Testing`|Automated regression testing and scenario simulations.|Implemented|
|`GameInterface`|Previously proposed dedicated presentation layer.|Postponed|
|`OutputLog`|Previously proposed centralized message log.|Postponed|

The current persistent console interface is implemented through the existing game and helper architecture.

The earlier `GameInterface` and `OutputLog` implementations remain postponed and should not be confused with the current operational interface.

### Supporting data structures

|Structure|Responsibility|
|---|---|
|`MissionAssignment`|Associates mission identifiers with assigned personnel identifiers.|
|`DailyProjectProgress`|Records project progression and completion information.|
|`DailyAnomalyStability`|Records daily anomaly stability changes.|
|`DailyStaffContribution`|Records personnel contributions during daily operations.|

Additional result types, enumerations, and records support validation, research categories, mission outcomes, and gameplay state.

### Ownership and data structure decisions

The project uses standard C++ containers and ownership mechanisms.

Documented architectural decisions include:

- `std::vector` for dynamic collections.
    
- `std::unique_ptr<Staff>` for polymorphic personnel ownership.
    
- `std::unique_ptr<FacilityProject>` for polymorphic facility project ownership.
    
- Value-based mission assignment records.
    
- Value-based anomaly and mission collections where appropriate.
    
- Permanent identifiers for entity lookup.
    
- References for controlled access to existing objects.
    
- Pointer-based lookup results where an object may not exist.
    
- Enumerations for structured result and state categories.
    
- Separate header and implementation files.
    

The distinction between value-based objects and dynamically owned polymorphic objects reflects the different lifetime and ownership requirements of the gameplay systems.

### Object-oriented programming principles

The project demonstrates practical use of:

- Encapsulation.
    
- Inheritance.
    
- Polymorphism.
    
- Abstraction.
    
- Composition.
    
- Object ownership.
    
- Dynamic memory management.
    
- Virtual functions.
    
- Class constructors.
    
- Accessor functions.
    
- Const-correctness.
    
- Separation of declarations and implementations.
    

---

## 4. Console Interface Progress

The console interface has undergone substantial refinement.

The current implementation uses a persistent two-panel layout that separates primary navigation from facility information and interactive gameplay output.

### Left-hand panel

The left-hand panel provides:

- Main menu navigation.
    
- Anomaly//Containment branding.
    
- ASCII artwork.
    
- Primary selection prompts.
    
- Communication notifications.
    
- Persistent navigation context.
    

### Right-hand panel

The right-hand panel provides:

- Facility status.
    
- Anomaly management.
    
- Staff management.
    
- Research interfaces.
    
- Facility upgrade interfaces.
    
- Department construction.
    
- Field Operations.
    
- Mission Board.
    
- Active Missions.
    
- Anomaly artwork.
    
- Daily Operations Summary.
    
- Gameplay feedback and validation messages.
    

### Facility status dashboard [FUTURE FEATURE]

The persistent dashboard displays:

- Current day.
    
- Available power.
    
- Available credits.
    
- Government funding per day.
    
- Research points.
    
- Facility stability.
    
- Registered anomalies.
    
- Registered personnel.
    

### Implemented interface improvements

- Persistent main menu.
    
- Fixed-position facility dashboard.
    
- Controlled cursor positioning.
    
- Right-panel clearing and refresh.
    
- Consistent menu headings.
    
- Improved selection prompts.
    
- Condensed personnel assignment listings.
    
- Personnel availability indicators.
    
- Condensed completed department listings.
    
- Paginated Mission Board.
    
- Active mission presentation.
    
- Anomaly artwork navigation.
    
- Secret Console navigation.
    
- Color-coded narrative notifications.
    
- Improved input validation.
    
- Improved output routing.
    
- Reduced unnecessary console clearing.
    
- Correction of duplicated or overlapping prompts.
    

### Historical interface architecture

An earlier interface development phase introduced a proposed `GameInterface` class and centralized `OutputLog` with a documented 100-message capacity.

Those components were subsequently postponed while course requirements and implementation complexity were evaluated.

The current persistent interface represents a separate, operational implementation using the existing `Game` and `Helper` components.

### Remaining interface refinements

- Staff roster pagination.
    
- Additional project completion notifications.
    
- More descriptive project failure messages.
    
- Continued consistency improvements across menu layouts.
    
- Additional testing of console alignment and output behavior.
    

---

## 5. Testing History

Automated testing has been used throughout development to validate gameplay behavior and reduce regressions.

Testing is supported by a dedicated `Testing` module.

The development process combines:

- Compilation verification.
    
- Automated regression testing.
    
- Individual gameplay system tests.
    
- Scenario simulations.
    
- Live gameplay testing.
    
- Interface verification.
    
- Dependency verification.
    
- Refactoring checkpoint validation.
    

### Historical testing checkpoints

|Test Area|Reported Result|Notes|
|---|---|---|
|Earlier overall regression suite|61/61 passed|Historical development checkpoint.|
|Research tests|12/12 passed|Research progression and dossier behavior.|
|Dossier display tests|Passed|Hidden and revealed information presentation.|
|Later overall regression suite|70 passed, 0 failed|Historical dossier/research checkpoint.|
|Department construction|Passed live testing|Requirements, prerequisites, progression, and completion.|
|Staff recruitment|Passed live testing|Hiring, resource deduction, and roster behavior.|
|Mission selection|Passed live testing|Mission selection and information display.|
|Mission deployment|Passed live testing|Personnel assignment and active mission registration.|
|Mission completion|Passed live testing|Outcomes and reward processing.|
|Secret Console|Passed live testing|Access, navigation, and message delivery.|
|Hidden anomaly discovery|Passed live testing|Registration and narrative integration.|

### Latest documented regression checkpoint

**Checkpoint:** 7I.3.2H

|Verification|Result|
|---|---|
|Automated regression tests passed|78|
|Automated regression tests failed|0|
|Scenario simulations executed|26,000|
|Facility upgrade implementation dependency checks|78 completed|
|Compilation errors|0|

The latest documented checkpoint included dependency verification of `FacilityUpgrade.cpp`.

Direct dependencies were corrected while preserving existing implementation behavior.

Live gameplay verification confirmed:

- Upgrade construction.
    
- Target upgrade level tracking.
    
- Personnel assignment.
    
- Daily project progression.
    
- Upgrade completion.
    
- Personnel release.
    

### Testing methodology

Following implementation or refactoring changes, the development process includes:

1. Identify the affected source files and dependencies.
    
2. Document the intended modification.
    
3. Apply the smallest practical change.
    
4. Compile the project.
    
5. Execute the applicable regression tests.
    
6. Perform live gameplay verification where necessary.
    
7. Record the results.
    
8. Document unresolved or deferred findings.
    
9. Proceed to the next controlled checkpoint.
    

Test totals are recorded as individual checkpoint results rather than combined into a cumulative total.

Historical regression suites may differ in organization, scope, and test count.

---

## 6. Refactoring and Quality Improvements

Development has expanded beyond feature implementation into a systematic review of the project's architecture and source code quality.

The refactoring process is intended to improve maintainability without introducing unnecessary gameplay changes.

### Refactoring objectives

- Eliminate redundant code.
    
- Remove unnecessary dependencies.
    
- Identify missing direct dependencies.
    
- Reduce reliance on transitive includes.
    
- Improve class responsibilities.
    
- Improve source file organization.
    
- Separate independent functionality.
    
- Consolidate repeated formatting logic.
    
- Improve readability.
    
- Preserve existing gameplay behavior.
    
- Reduce future implementation complexity.
    
- Document architectural findings.
    

### Completed architectural improvements

- Separation of startup functionality from `main.cpp`.
    
- Creation of the `StartupSequence` component.
    
- Separation of artwork debugging functionality.
    
- Consolidation of shared utility functionality.
    
- Centralization of anomaly identifier formatting.
    
- Improved console presentation helpers.
    
- Improved personnel assignment integration.
    
- Improved project lifecycle coordination.
    
- Separation of testing functionality.
    
- Improved input validation.
    
- Improved resource preservation during rejected operations.
    
- Improved ownership management.
    
- Continued direct dependency auditing.
    

### Startup architecture

The program entry point has been simplified so that startup presentation and gameplay execution are handled through separate components.

The startup sequence is responsible for presentation and initialization-related behavior, while the `Game` class manages normal gameplay execution.

This reduces the responsibilities of `main.cpp` and provides a clearer separation between initialization and the persistent game loop.

### Dependency auditing

A systematic dependency review is being conducted across the project.

The review identifies:

- Required direct includes.
    
- Unnecessary includes.
    
- Transitive dependency reliance.
    
- Forward declaration opportunities.
    
- Declaration and implementation inconsistencies.
    
- Potential architectural improvements.
    
- Redundant functionality.
    
- Deferred structural concerns.
    

Individual findings are assigned reference identifiers to maintain traceability.

### Latest documented dependency checkpoint

**Checkpoint:** 7I.3.2H  
**File reviewed:** `FacilityUpgrade.cpp`

Completed changes:

- Added the direct dependency on `FacilityProject.h`.
    
- Added the direct dependency on `<string>`.
    
- Added the direct dependency on `<vector>`.
    
- Preserved both original includes.
    
- Established five direct includes.
    
- Resolved findings REF-795 through REF-797.
    
- Recorded and deferred findings REF-798 through REF-810.
    

Preserved implementation characteristics:

- All seven implementation function definitions.
    
- Existing private data members.
    
- Constructor initialization.
    
- Inheritance behavior.
    
- Move semantics.
    
- Project lifecycle delegation.
    
- Getter behavior.
    
- Existing gameplay functionality.
    

`FacilityUpgrade.h` and `FacilityProject.h` remained unchanged during this implementation checkpoint.

Previously deferred structural findings remain documented, and REF-077 remains open.

### Refactoring principles

The current refactoring process follows several guiding principles:

- Do not modify unrelated functionality.
    
- Do not introduce speculative architectural changes.
    
- Preserve existing public behavior.
    
- Resolve dependency issues independently where practical.
    
- Separate immediate corrections from larger structural proposals.
    
- Verify changes before proceeding.
    
- Maintain a record of deferred findings.
    
- Avoid treating successful compilation as the sole indicator of correctness.
    

This approach allows the codebase to remain operational while undergoing continued architectural improvement.

---

## 7. Project Management and Git Workflow

Project development is managed using Git and GitHub.

The project workflow supports incremental development, source control, issue tracking, milestone documentation, and controlled integration.

### Established workflow practices

- Development through the `dev` branch.
    
- Meaningful commits describing implementation changes.
    
- GitHub Project board organization.
    
- Issue-based development planning.
    
- Task tracking through workflow stages.
    
- Weekly development check-ins.
    
- Milestone documentation.
    
- Instructor access to the Project board.
    
- Repository documentation.
    
- Development progress summaries.
    
- Version control and Markdown documentation.
    

### Development documentation

Project documentation includes:

- Project proposal.
    
- README documentation.
    
- Weekly development check-ins.
    
- Stand-up reports.
    
- Project Progression Summary.
    
- Milestone planning worksheets.
    
- Version control documentation.
    
- Master Anomaly Registry.
    
- Refactoring findings.
    
- Dependency audit records.
    
- Testing and verification records.
    

### Milestone 2 development tracking

The current milestone includes documented progress in:

- Facility management expansion.
    
- Personnel specialization.
    
- Department construction.
    
- Field Operations.
    
- Mission completion and rewards.
    
- Anomaly research.
    
- Narrative communications.
    
- Hidden anomaly discovery.
    
- Console interface refinement.
    
- Startup architecture.
    
- Automated testing.
    
- Systematic code refactoring.
    

### Repository verification items

Before milestone submission, the following repository activities should be verified:

- Current development changes are committed.
    
- Development changes are pushed to the intended branch.
    
- GitHub issues reflect actual development status.
    
- Documentation reflects current functionality.
    
- Relevant project board tasks are updated.
    
- Pull requests are reviewed and merged as required.
    
- The intended milestone version is present on the submission branch.
    

Repository operations are not considered complete solely because their corresponding gameplay features have been implemented.

---

## 8. Current Focus

The current development focus has shifted from initial feature implementation toward architectural stabilization, system integration, and preparation for future gameplay expansion.

### Primary focus: systematic refactoring

Current work includes:

- Reviewing header and implementation dependencies.
    
- Identifying unnecessary includes.
    
- Adding missing direct dependencies.
    
- Documenting structural findings.
    
- Resolving isolated implementation issues.
    
- Preserving existing behavior.
    
- Performing regression testing.
    
- Verifying gameplay after modifications.
    

### Secondary focus: gameplay refinements

Identified refinements include:

- Additional upgrade completion notifications.
    
- Additional department completion notifications.
    
- Skill-based Mission Specialist proficiency.
    
- Staff roster pagination.
    
- More descriptive project failure messages.
    
- Continued interface consistency improvements.
    
- Additional research reward integration.
    

### Upcoming feature development

Planned major systems include:

- Random facility events.
    
- Narrative-driven incidents.
    
- Technology development.
    
- Additional anomaly research effects.
    
- Additional department functionality.
    
- Persistent save and load functionality.
    
- Expanded anomaly discovery.
    
- Gameplay balancing.
    

New feature development will continue alongside controlled architectural improvements.

---

## 9. Known Bugs, Deferred Work, and Verification Items

### Current known bug status

No unresolved compilation errors were reported at the latest documented regression checkpoint.

All 78 regression tests passed with zero failures.

This does not establish that the entire project is free of defects. Additional integration testing, live gameplay testing, and architectural review remain necessary.

### Open refactoring findings

- REF-077 remains open.
    
- REF-798 through REF-810 have been recorded and deferred.
    
- Previously documented structural findings remain deferred.
    
- Additional dependency reviews remain in progress.
    

Deferred findings are retained for future review rather than being treated as completed work.

### Gameplay refinements

- Derive Mission Specialist proficiency from personnel skill level.
    
- Determine the final proficiency mapping between skill levels 1 and 20.
    
- Improve project completion notifications.
    
- Improve project failure explanations.
    
- Implement staff roster pagination.
    
- Expand anomaly research benefits.
    
- Verify archive synchronization following anomaly discovery.
    
- Continue mission balancing.
    
- Continue facility economic balancing.
    

### Planned major features

|Feature|Status|
|---|---|
|Random facility events|Planned|
|Narrative-driven events|Planned|
|Technology development|Planned|
|Persistent save functionality|Planned|
|Persistent load functionality|Planned|
|Engineer personnel specialization|Planned|
|Additional department benefits|Planned|
|Expanded anomaly research effects|Incomplete / expanding|
|Additional anomaly discovery methods|Planned|
|Dedicated `GameInterface` architecture|Postponed|
|Centralized `OutputLog`|Postponed|

### Random event system concept

The proposed random event system will introduce additional variation into daily facility operations.

Potential event categories include:

- Beneficial events, such as anomaly discoveries or resource gains.
    
- Adverse events, such as resource losses or operational disruptions.
    
- Benign events, including unusual observations and atmospheric incidents.
    
- Narrative events connected to established anomalous entities.
    

AX000 and AX008 may participate in future narrative event progression.

These concepts remain planned and should not be described as implemented gameplay.

### Persistence requirements

Persistent save and load functionality remains an important outstanding course requirement.

Future implementation will need to account for:

- Facility resources.
    
- Current day.
    
- Registered anomalies.
    
- Anomaly stability.
    
- Staff roster.
    
- Personnel condition.
    
- Personnel assignments.
    
- Facility upgrade levels.
    
- Completed departments.
    
- Active construction projects.
    
- Research progression.
    
- Mission progression.
    
- Narrative unlock states.
    
- Read and unread communications.
    

The final persistence design and serialization format remain to be determined.

---

## 10. Anomaly Registry Reference

Anomaly//Containment uses permanent AX-series identifiers to represent anomalous entities.

The Master Anomaly Registry serves as the authoritative reference for anomaly names, descriptions, identifiers, artwork, and related narrative information.

The previous progression summary recorded a planned registry containing 60 anomalies. This should not be interpreted as confirmation that all 60 are currently implemented, discoverable, or available during normal gameplay.

### Recorded anomaly references

|Identifier|Recorded Name|Notes|
|---|---|---|
|AX000|Restricted narrative entity|Associated with Secret Console communications.|
|AX001|Whispering Archive|Recorded starter anomaly.|
|AX002|Forgotten Signal|Recorded starter anomaly.|
|AX008|Asphodel|Hidden discovery and narrative communications.|

Additional anomaly entries are maintained separately in the Master Anomaly Registry.

### Registry design principles

- Anomaly identifiers remain permanent.
    
- Anomaly names and descriptions are maintained in authoritative records.
    
- Registered anomalies are distinguished from planned anomalies.
    
- Hidden anomalies require appropriate discovery conditions.
    
- Anomaly artwork is associated with individual registry entries.
    
- Narrative information may be restricted through progression.
    
- Research may reveal additional anomaly information.
    

The complete registry should be updated directly from the current authoritative source rather than reconstructed from historical summaries.

---

## 11. Progression Timeline

### Phase 1: Foundation and core gameplay

- Established the C++ project.
    
- Organized gameplay into classes.
    
- Separated header and implementation files.
    
- Implemented facility resources.
    
- Implemented day progression.
    
- Implemented anomaly registration.
    
- Implemented anomaly stability and maintenance.
    
- Implemented staff recruitment.
    
- Implemented research points.
    
- Established basic menu navigation.
    
- Implemented input validation.
    

### Phase 2: Facility management expansion

- Added specialized personnel.
    
- Implemented daily personnel contributions.
    
- Added facility upgrade projects.
    
- Implemented concurrent project management.
    
- Implemented upgrade progression.
    
- Added department construction.
    
- Implemented department prerequisites.
    
- Integrated personnel assignment tracking.
    
- Implemented project completion and staff release.
    
- Expanded daily facility operations.
    

### Phase 3: Research and progression

- Expanded anomaly dossiers.
    
- Implemented restricted information sections.
    
- Integrated research point requirements.
    
- Implemented research progression.
    
- Added research completion and rewards.
    
- Expanded anomaly artwork integration.
    
- Established anomaly discovery mechanisms.
    

### Phase 4: Field Operations expansion

- Implemented Operations Center access requirements.
    
- Created mission definitions.
    
- Implemented Mission Database.
    
- Added Mission Board navigation.
    
- Added mission selection.
    
- Implemented personnel assignment.
    
- Added Mission Specialist personnel.
    
- Implemented mission deployment.
    
- Implemented active mission tracking.
    
- Integrated daily mission progression.
    
- Implemented mission outcomes.
    
- Implemented mission rewards.
    
- Verified mission completion through live gameplay.
    

### Phase 5: Interface and narrative expansion

- Implemented persistent two-panel console presentation.
    
- Improved cursor positioning.
    
- Improved menu navigation.
    
- Improved personnel selection interfaces.
    
- Added compact Daily Operations Summary.
    
- Added anomaly artwork viewing.
    
- Implemented Secret Console access.
    
- Implemented incoming communications.
    
- Implemented message archives.
    
- Implemented narrative notification behavior.
    
- Added hidden anomaly discovery.
    
- Integrated AX000 and AX008 communications.
    

### Phase 6: Architectural stabilization and refactoring

- Simplified the program entry point.
    
- Separated startup presentation.
    
- Separated artwork debugging functionality.
    
- Improved shared utility organization.
    
- Began systematic dependency auditing.
    
- Documented refactoring findings.
    
- Distinguished immediate corrections from deferred structural work.
    
- Expanded regression verification.
    
- Executed large-scale scenario simulations.
    
- Preserved existing gameplay behavior throughout controlled refactoring checkpoints.
    

### Phase 7: Future expansion

Planned development includes:

- Continued architectural refinement.
    
- Random facility events.
    
- Narrative-driven incidents.
    
- Technology development.
    
- Expanded anomaly research.
    
- Additional personnel and department functionality.
    
- Persistent save and load functionality.
    
- Gameplay balancing.
    
- Final integration and course requirement verification.
    

---

## 12. Overall Assessment

Anomaly//Containment has progressed from a foundational text-based C++ project into a modular facility management simulation containing numerous interconnected gameplay systems.

The project currently demonstrates operational anomaly containment, facility resource management, specialized personnel, research progression, infrastructure upgrades, department construction, field operations, mission outcomes, narrative communications, hidden discoveries, and persistent console presentation.

A significant achievement of this development phase has been the integration of systems that share resources, personnel, progression conditions, and operational state.

Personnel assignments, for example, must remain consistent across construction projects and field operations. Anomaly stability affects government funding, while facility resources influence maintenance, construction, and operational capabilities.

These relationships establish a more cohesive simulation rather than a collection of isolated features.

Development has also expanded into software quality and architectural maintenance. The systematic refactoring process demonstrates the importance of direct dependency management, clear class responsibilities, appropriate object ownership, regression testing, and documented implementation decisions.

The project provides practical experience with:

- C++ programming.
    
- Object-oriented software design.
    
- Inheritance and polymorphism.
    
- Encapsulation and abstraction.
    
- Dynamic memory management.
    
- Smart pointers.
    
- Standard library containers.
    
- Modular source organization.
    
- Input validation.
    
- Debugging.
    
- Automated regression testing.
    
- Scenario simulation.
    
- Software architecture.
    
- Dependency management.
    
- Git and GitHub workflows.
    
- Technical documentation.
    
- Incremental software development.
    

The project remains under active development.

Its current priority is maintaining a reliable foundation while preparing for additional gameplay systems, persistent data storage, expanded narrative content, and final course requirement verification.

---

## 13. Update Log

This section preserves historical milestones and records subsequent development progress.

|Date / Development Period|Progress / Change|Testing / Notes|
|---|---|---|
|Nov. 26, 2026|Facility upgrade mechanics verified. Power Infrastructure and Research Laboratories reached Level 1/3.|Concurrent projects, requirements, progression, and personnel release tested.|
|Nov. 27, 2026|Refactoring, personnel condition display, and testing-module cleanup.|Historical regression checkpoint: 61/61 passed.|
|Nov. 28, 2026|Dossier display and initial interface architecture developed.|Historical regression checkpoint: 70 passed, 0 failed.|
|Nov. 29, 2026|Department construction, mission selection, personnel assignments, project tracking, and documentation expanded.|Construction and assignment testing successful. Mission reward integration remained an outstanding item at that checkpoint.|
|Nov. 30 – Dec. 6, 2026|Facility management, department construction, research, and personnel assignment integration expanded.|Live gameplay verification performed across multiple systems.|
|Nov. 30 – Dec. 6, 2026|Field Operations expanded into a complete mission lifecycle.|Mission deployment, progression, outcomes, rewards, and personnel release verified.|
|Nov. 30 – Dec. 6, 2026|Persistent console interface and Daily Operations Summary implemented and refined.|Menu navigation, cursor positioning, panel output, and assignment displays tested.|
|Nov. 30 – Dec. 6, 2026|Secret Console, hidden anomaly discovery, and AX000/AX008 narrative communications implemented.|Message delivery, notification behavior, archive access, and hidden registration verified.|
|Nov. 30 – Dec. 6, 2026|Startup and artwork debugging responsibilities separated into dedicated components.|Compilation and functionality verified during development checkpoints.|
|Nov. 30 – Dec. 6, 2026|Systematic dependency auditing and refactoring initiated.|Findings documented, isolated corrections implemented, and structural concerns deferred.|
|Dec. 5, 2026|Checkpoint 7I.3.2H completed for `FacilityUpgrade.cpp`.|78 dependency checks completed; REF-795–REF-797 resolved; REF-798–REF-810 deferred.|
|Dec. 5, 2026|Latest documented regression and scenario verification completed.|78 tests passed, 0 failed, 26,000 scenario simulations, zero compilation errors.|
|Dec. 6, 2026|Milestone 2 development documentation and Project Progression Summary updated.|Implemented systems, planned features, testing history, and refactoring findings consolidated.|

---

## 14. Accuracy Notes for Future Updates

This document is a living development summary rather than a replacement for reviewing the current source code.

Future updates should follow these documentation standards:

- Distinguish implemented, tested, planned, postponed, and deferred functionality.
    
- Record testing results with their associated dates or checkpoints.
    
- Do not combine unrelated regression test totals.
    
- Distinguish automated testing from live gameplay verification.
    
- Preserve historical milestones even when implementation details change.
    
- Update current behavior when earlier mechanics are superseded.
    
- Verify class inventories against the current source tree.
    
- Verify resource values and gameplay specifications against current implementations.
    
- Update anomaly information using the authoritative Master Anomaly Registry.
    
- Distinguish planned registry entries from implemented anomalies.
    
- Keep known bugs and open findings visible until resolved and verified.
    
- Document refactoring decisions and preserved behavior.
    
- Do not mark deferred findings as completed.
    
- Distinguish gameplay implementation from GitHub issue completion.
    
- Verify repository operations before documenting them as completed.
    
- Avoid exposing hidden gameplay commands or unnecessary narrative spoilers.
    
- Append future development milestones to the Update Log.
    

### Current documented project snapshot

|Category|Current Recorded Status|
|---|---|
|Project status|Active development|
|Current milestone|Milestone 2|
|Facility upgrade categories|4|
|Maximum levels per upgrade|3|
|Total available upgrade levels|12|
|Facility departments|10|
|Implemented personnel specializations|6|
|Registered mission definitions|20|
|Mission Board pages|4|
|Missions per page|5|
|Persistent console interface|Implemented|
|Daily Operations Summary|Implemented|
|Field Operations|Operational|
|Secret Console|Implemented|
|Narrative communications|Implemented|
|Hidden anomaly discovery|Implemented|
|Startup separation|Implemented|
|Systematic refactoring|In progress|
|Latest regression tests passed|78|
|Latest regression tests failed|0|
|Latest scenario simulations|26,000|
|Latest reported compilation errors|0|
|Save and load functionality|Planned|
|Technology development|Planned|
|Random event system|Planned|

---

**Anomaly//Containment remains an evolving software development project. Each implementation checkpoint contributes not only to the expansion of gameplay but also to the improvement of the project's architecture, reliability, maintainability, and long-term development potential.**









