# Anomaly//Containment: Project Progression Summary

> **Project type:** C++ text-based facility management and simulation game  
> **Status:** Active development  
> **Last updated:** November 29, 2026  
> **Purpose of this document:** A living record of the project's development, implemented systems, architecture, mechanics, testing, refactoring, and outstanding work.

---

## 1. Project Overview

**Anomaly//Containment** is a text-based facility management and simulation game. The player manages a facility responsible for containing anomalous entities while maintaining resources, personnel, containment stability, research, infrastructure, and field operations.

The project has grown from a foundational console game into a collection of interconnected management systems. Its design emphasizes resource management, progression over time, personnel allocation, containment upkeep, facility expansion, research, and missions.

### Core gameplay loop and goals

- Manage facility resources, including credits and power.
- Maintain facility stability and anomaly containment.
- Hire, manage, and assign personnel.
- Research anomalous subjects and unlock information/progression.
- Upgrade facility capabilities.
- Construct departments with prerequisites, staffing, costs, and time requirements.
- Assign personnel to field missions and progress operations over in-game days.
- Advance time and handle daily systems such as government funding, project construction, and mission progression.

---

## 2. Major Systems Implemented

### Facility management

The `Facility` class acts as the central management layer for the game. It tracks and coordinates important facility state, including:

- Current day and day progression.
- Credits and power.
- Government funding.
- Facility stability.
- Research points and progression.
- Facility upgrades and upgrade levels.
- Staff roster and availability.
- Anomaly registry and anomaly access.
- Department construction projects.
- Mission data, active missions, and staff assignment records.
- Facility status and management operations.

Facility initialization has been confirmed to include three starter anomalies, initial resources, and a starting day:

- **AX001 – The Whispering Archive** (stability initialized at 85)
- **AX002 – The Shifting Corridor** (stability initialized at 55)
- **AX003 – The Forgotten Signal** (stability initialized at 20)

> Note: Official anomaly naming and registry details are logged in the project's current Master Anomaly Registry. There are currently 60 total Anomaly.

### Anomaly management and containment

Anomaly management includes a registry of anomalous entities, stable identifiers, containment/stability tracking, anomaly lookup, display, and maintenance operations.

Confirmed design and behavior:

- Anomalies use permanent identifiers (AX-series IDs).
- Anomaly lookup uses identifiers rather than a separate ID-mapping subsystem.
- Stability is constrained/clamped to valid limits.
- Maintenance checks for invalid anomaly IDs and preserves resources when a request is invalid.
- Anomaly maintenance and containment operations are integrated with facility resources.
- Anomaly display and stability information are part of the management interface.
- The facility begins with three collected starter anomalies and their dossiers available for study and containment.

### Dossier and archive research

The dossier system provides information about anomalies that can be revealed through research.

Implemented behavior includes:

- Dossier displays hide unrevealed sections.
- Unlocked/revealed sections become visible.
- Dossier title and footer persist in the display.
- Dossier artwork is retained in the presentation.
- The research/dossier display checks were reported passing.
- The archive/dossier navigation is part of the broader interface.

A deferred integration item is to ensure the archive's collected-dossier information stays synchronized with the Facility's live anomaly roster as new anomalies are discovered.

### Staff management

Staff management includes hiring, roster display, availability, assignment, and personnel condition.

Confirmed functionality:

- Hiring staff and adding them to the roster.
- Tracking staff condition.
- Displaying staff information and roster data.
- Managing availability.
- Assigning staff to facility projects and missions.
- Releasing staff back to the available pool when assignments/projects finish.
- Preventing staff from being dismissed while assigned, where applicable.
- Preventing double-booking across facility upgrades, department construction, and active missions.

A staff display enhancement was completed to show personnel condition in `Staff::displayInfo()`.

The project includes staff role/specialization types, including examples such as `Researcher`, `Technician`, `SecurityOfficer`, `MedicalOfficer`, and `ContainmentSpecialist`. 
Planned Staff roles: `Mission Specialist`, `Engineer`

### Research and progression

The research system tracks research points and progression, including the ability to spend points toward unlocks or improvements.

Confirmed elements:

- Research points are tracked by the facility.
- Research progression and point-spending functionality has been implemented.
- Research tests were reported passing (12/12 in a prior test run).
- Dossier information is revealed through the research flow.
- Research is connected to facility progression and unlockable capabilities.

### Facility upgrades

Facility upgrades use timed projects, resource requirements, staff requirements, and persistent upgrade levels.

Confirmed upgrade types and specifications from a prior implementation checkpoint:

|Upgrade|Credit Cost|Construction Time|Staff Required|
|---|--:|--:|--:|
|Power Infrastructure|300|3 days|2|
|Containment Systems|350|4 days|2|
|Facility Expansion|500|5 days|3|
|Research Laboratories|400|4 days|2|

Confirmed functionality from upgrade testing:

- Concurrent projects can be active.
- Credits are checked and charged.
- Staff are assigned to projects and released when projects finish.
- Invalid project starts are rejected.
- Assigned staff cannot be dismissed when dismissal would violate assignment rules.
- Project completion permanently updates upgrade levels.
- Power Infrastructure and Research Laboratories reached Level 1 of 3 during a recorded checkpoint.
- Project completion and staff release behavior were tested.

### Facility department construction

A separate department construction system was implemented, using department project objects and construction progression.

Confirmed mechanics:

- Ten department construction projects are defined.
- Departments have credit costs, staff requirements, construction durations, and prerequisite conditions.
- Departments can be constructed over time rather than instantly.
- Staff are assigned during construction and released upon completion.
- Construction prerequisites control which departments can be built.
- Invalid construction attempts are rejected when requirements are not met.
- Credits and staffing requirements are validated.
- Completion unlocks additional department availability and functionality.
- Construction timers advance through day progression.
- Department projects are stored polymorphically using `std::unique_ptr<FacilityDepartmentProject>` in a vector.

Confirmed department specifications (available information; incomplete list):

| Department                    |  Cost | Staff | Construction Time | Prerequisite                                         |
| ----------------------------- | ----: | ----: | ----------------: | ---------------------------------------------------- |
| Operations Center             |   400 |     2 |            3 days | None confirmed                                       |
| Research Laboratory           |   450 |     2 |            4 days | None confirmed                                       |
| Engineering Workshop          |   500 |     2 |            4 days | Research Laboratory                                  |
| Personnel Quarters            |   600 |     3 |            5 days | None confirmed                                       |
| Medical Wing                  |   700 |     2 |            5 days | Personnel Quarters                                   |
| Secure Storage                |   500 |     2 |            4 days | Operations Center                                    |
| Containment Monitoring        |   800 |     3 |            6 days | Research Laboratory                                  |
| Intelligence Division         |   900 |     2 |            6 days | Operations Center                                    |
| Advanced Development Division | 1,200 |     3 |            7 days | Engineering Workshop, Containment Monitoring         |
| Facility Expansion            |  1500 |     4 |            8 days | Intelligence Division, Advanced Development Division |

The Operations Center completion is a confirmed progression gate for Field Operations access. It also unlockes Secure Storage and Intelligence Division in the department prerequisite system.

> Facility Expansion can unlock additional Departments in future development.

### Field Operations and missions

Field Operations is an expanding system for sending personnel on missions outside the facility.

Confirmed functionality:

- Field Operations access is gated by Operations Center completion.
- Field Operations menu includes a Mission Board and Active Missions.
- Missions can be selected and viewed by ID.
- Mission data includes mission identity, description, location, staff requirements, duration, rewards, remaining time, and active/completed state.
- Mission assignments track assigned staff.
- Staff availability is integrated with mission assignment.
- Mission assignments prevent double-booking staff already committed to upgrades, construction, or other missions.
- Mission progression is intended to advance over in-game days.
- Mission deployment and reward completion are still in development.

### Mission data and assignment architecture

`Mission` represents the mission definition and progression state. Confirmed fields/behaviors include:

- Mission ID and identifying information.
- Description and location.
- Personnel requirements.
- Duration.
- Credit and research-point rewards.
- Days remaining.
- Active/completed status.
- `startMission()`.
- `advanceMission()`.
- Accessors for mission information/state.

`MissionAssignment` is a value-based record that stores:

- Mission ID.
- Assigned staff IDs.

Facility stores assignment records and includes a lookup function `findMissionAssignment(int)` that returns the matching record or `nullptr` when no matching assignment exists.

Mission assignments are stored as ordinary objects, while polymorphic department project objects are stored using `std::unique_ptr`. This reflects the different ownership/design needs of the two systems.

### Government funding and day advancement

The facility has a daily advancement system that progresses timed systems and delivers government funding.

Confirmed behavior:

- Day advances through the game's progression function.
- Government funding is received daily.
- Government funding was confirmed at 200 credits/day in a recent checkpoint.
- Facility construction timers advance.
- Upgrade project progression is supported.
- Mission progression is intended to advance through day advancement.
- Mission rewards were confirmed in a recent checkpoint.

---

## 3. Classes and Architecture

The following is a class inventory based on known implementation and project checkpoints. It is not guaranteed to be a complete source-tree listing; verify class declarations against the current repository.

### Core gameplay classes

| Class                       | Responsibility                                                                                                                         |
| --------------------------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| `Facility`                  | Central state and management of resources, staff, anomalies, research, day progression, upgrades, departments, and mission operations. |
| `Anomaly`                   | Represents an anomalous entity, its identity/data, containment condition, stability, and maintenance behavior.                         |
| `Staff`                     | Represents personnel information, condition, availability, and staff-related behavior.                                                 |
| `Research`                  | Research progression and research-point spending/unlock logic.                                                                         |
| `Mission`                   | Mission definitions, requirements, rewards, duration, and progression/status.                                                          |
| `MissionAssignment`         | Value record tracking mission ID and assigned staff IDs.                                                                               |
| `FacilityProject`           | Base/general facility project structure for timed upgrade work.                                                                        |
| `FacilityUpgrade`           | Specific facility upgrade project and upgrade progression.                                                                             |
| `FacilityDepartmentProject` | Department construction project, requirements, prerequisites, duration, and completion.                                                |

### Personnel specialization classes

Known examples of personnel subclasses/specializations:

- `Researcher`
- `Technician`
- `SecurityOfficer`
- `MedicalOfficer`
- `ContainmentSpecialist`

Planned personnel subclasses/specializations: `Mission Specialist`, `Engineer`

### Interface and support classes/modules

| Class / module              | Responsibility                                                           |
| --------------------------- | ------------------------------------------------------------------------ |
| `GameInterface` [POSTPONED] | Interface layer and game presentation/menu handling.                     |
| `OutputLog`  [POSTPONED]    | Stores and renders recent game messages; confirmed 100-message capacity. |
| `Helper` utilities          | Shared console/helper functionality.                                     |
| `Testing` module            | Automated test functions for gameplay systems.                           |

Known supporting files/features include `Subject.h`, `SubjectIcon.h`, Windows console helpers, banner presentation, and console cursor/window management. GameInterface and OutputLog have been postponed and removed from development at this time.

### Ownership and data structure decisions

- `Facility` stores department projects as `std::unique_ptr<FacilityDepartmentProject>` in a vector to support polymorphic project types and ownership by the facility.
- `MissionAssignment` is stored as an ordinary value object in the facility because it is a simple assignment record containing mission ID and staff IDs.
- A lookup helper `findMissionAssignment(int)` finds the assignment record for a mission.
- Permanent anomaly IDs are used directly for lookup; a separate ID-mapping subsystem was not added.

---

## 4. Console Interface Progress

A persistent console interface foundation has been developed.

Confirmed work:

- `GameInterface` interface foundation.
- Read-only access to Facility information for rendering.
- Fixed-panel layout.
- Facility dashboard.
- Staff summary.
- Active Projects display.
- Anomaly Registry display.
- Operations Log renderer.
- 11-option main menu.
- Integration with the game loop.
- Windows console cursor positioning.
- Console window maximize helper.
- Persistent dashboard refresh after actions rather than repeatedly pausing/clearing the screen.
- Output log capacity of 100 messages.

Known menu navigation includes Field Operations at option 11, with the Mission Board and Active Missions routes. Field Operations is gated by the Operations Center completion.

Runtime testing of layout, panel alignment, and output routing was still a follow-up at the last interface checkpoint. This feature has been removed from development and postponed until I verify it will not conflict with course requirements and rubrics.

---

## 5. Testing History

Automated testing has been used throughout development to validate features and reduce regressions.

Recorded checkpoints:

| Test Area                          | Reported Result                                              | Notes                                                                                        |
| ---------------------------------- | ------------------------------------------------------------ | -------------------------------------------------------------------------------------------- |
| Earlier overall project test suite | 61/61 passed                                                 | At an earlier checkpoint                                                                     |
| Research tests                     | 12/12 passed                                                 | Research progression/dossier work                                                            |
| Dossier display tests              | Passed                                                       | Unrevealed sections hidden; unlocked sections visible; title/footer/artwork retained         |
| Later overall suite                | 70 passed, 0 failed                                          | Includes research/dossier display checkpoint                                                 |
| Department construction tests      | Working, play tested                                         | Construction requirements, timers, prerequisites, staffing, completion, rejection conditions |
| Mission selection                  | Working, play tested                                         | Mission ID 1, “Echoes of the Past,” was selected and displayed correctly                     |
| Staff hiring tests                 | Working, play tested                                         | Hiring, credit deduction, staff discovery/roster behavior                                    |
| Compilation checkpoints            | Zero errors, debugging resolved any errors as they presented | Project compiled successfully at multiple checkpoints                                        |

> Automated tests were later commented out in `main.cpp` so that tests do not run or display during normal game startup. The testing module remains available for re-enabling tests during development.

---

## 6. Refactoring and Quality Improvements

Development has included architectural cleanup and improvements beyond adding gameplay.

Confirmed work:

- Refactoring gameplay into separate classes and header/source files.
- Improving class responsibilities and file organization.
- Working with object ownership and `std::unique_ptr`.
- Keeping mission assignment records as simple value objects.
- Integrating staff availability across multiple assignment systems.
- Preventing personnel double-booking.
- Improving validation for invalid IDs and project starts.
- Preserving resource values when invalid maintenance operations are attempted.
- Stability range validation/clamping.
- Moving tests into a separate testing module.
- Keeping automated tests out of normal gameplay startup.
- Improving staff condition display.
- Integrating an output log and persistent dashboard interface.

The project has been used to explore C++ class design, encapsulation, inheritance, object ownership, vectors, pointers, `unique_ptr`, modular file organization, debugging, testing, and how to coordinate systems that share resources.

---

## 7. Project Management and Git Workflow

Project development is managed using Git and GitHub.

Confirmed workflow practices:

- Development work is performed on the `dev` branch.
- Changes are tracked through meaningful commits with informative descriptions.
- A GitHub Project board has been created.
- Issues are linked to the project board and moved through workflow stages.
- Week 2 and Week 3 issues have been assigned/planned.
- The instructor has been granted access to the Project board.
- Latest development work was pushed to `dev` at the last milestone checkpoint.
- README contains a weekly check-in and a final stand-up.
- README in /docs contains a full project progress summary.
- A Version Control & Markdown document was completed for the project documentation.

### Milestone 1 submission workflow remaining at last update

- Verify the proposal and `/docs` contents.
- Create a Pull Request from `dev` into `main`.
- Link the PR to the project board.
- Review the PR.
- Merge the PR and verify it is closed.
- Confirm the `main` branch contains the intended milestone version.
- Submit the repository link and project proposal.

---

## 8. Current Focus

At the latest checkpoint, development focus was expanding **Field Operations**.

Implemented/working portions include mission selection and assignment, mission data display, staff assignment records, and staff availability integration.

The next development areas include:

- Mission deployment.
- Mission day progression.
- Mission completion.
- Reward distribution.
- Fixing the outstanding mission-reward issue.
- Continuing facility/department progression.
- Verifying the persistent dashboard and Operations Log behavior in runtime.

---

## 9. Known Bugs, Deferred Work, and Verification Items

### Outstanding bug

- **None** 

### Deferred integration/verification

- Ensure archive/dossier collection stays synchronized with the Facility's live anomaly roster when anomalies are discovered.
- Runtime verify persistent console panels, spacing, and alignment.
- Verify gameplay messages are routed into the Operations Log.
- Confirm current interface behavior and menu navigation.
- Verify the complete current anomaly registry and all official descriptions.
- Verify complete list of staff subclasses.

---

## 10. Anomaly Registry Reference

The project uses AX-series permanent anomaly identifiers. The following starter anomalies are confirmed from the Facility initialization checkpoint:

|ID|Name at confirmed checkpoint|Initial stability|
|---|---|--:|
|AX001|The Whispering Archive|85|
|AX002|The Shifting Corridor|55|
|AX003|The Forgotten Signal|20|

The project has a larger Master Anomaly Registry, but the complete authoritative AX001–AX020 list and descriptions should be copied from the latest user-confirmed registry/source file before this section is finalized. Do not reconstruct titles or descriptions from older, superseded lists.

---

## 11. Progression Timeline

### Foundation and core gameplay

- Established the C++ project and organized gameplay into classes and separate source/header files.
- Created the Facility foundation and initial resources/day state.
- Added the starter anomaly registry and anomaly lookup/display.
- Implemented containment stability and maintenance mechanics.
- Added staff classes and roster/hiring mechanics.
- Added research points, progression, and dossier access.
- Added facility upgrades with resource/staff costs and construction durations.
- Added day advancement and daily government funding.

### Facility management expansion

- Added multiple facility upgrade types and concurrent project handling.
- Implemented project requirement validation, staffing assignment, completion, and staff release.
- Added facility departments with prerequisites, costs, staff requirements, and construction durations.
- Implemented construction progression through days.
- Added validation/rejection behavior for unmet requirements.
- Integrated completed departments with facility progression and menu access.

### Field Operations expansion

- Created mission data and mission selection.
- Implemented Mission Board and Active Missions menu pathways.
- Added mission requirements, durations, rewards, and statuses.
- Implemented mission staff assignment tracking.
- Integrated assigned staff with availability and double-booking prevention.
- Began mission deployment and progression work.
- Identified reward application as an outstanding issue.

### Testing and architecture

- Built automated testing modules and recorded multiple successful test checkpoints.
- Separated tests from normal startup.
- Refined object ownership and value-vs-pointer design.
- Improved personnel condition display.
- Developed persistent console UI, dashboard panels, and Operations Log foundation.

---

## 12. Overall Assessment

Anomaly//Containment has progressed from a basic text-based C++ project into a modular facility-management simulation with multiple interconnected systems. Its implemented foundation includes anomaly containment, facility resources and stability, personnel management, research, timed facility upgrades, department construction, day advancement, mission selection, and staff assignment.

The most significant architectural challenge has been coordinating systems that depend on shared resources and personnel while keeping their responsibilities separated. This has provided practical experience with class design, encapsulation, inheritance, object ownership, `unique_ptr`, value objects, modular file organization, validation, automated testing, and debugging.

Development is ongoing. The project is not considered finished, and Field Operations, mission completion/rewards, interface verification, and further expansion remain active areas of work.

---

## 13. Update Log

Use this section to append future milestones as development continues.

|Date|Progress / Change|Testing / Notes|
|---|---|---|
|Nov. 26, 2026|Facility upgrade project mechanics verified; Power Infrastructure and Research Laboratories reached Level 1/3.|Concurrent projects, resource/staff validation, completion and staff release tested.|
|Nov. 27, 2026|Refactoring, staff condition display, and testing-module cleanup checkpoints.|Earlier overall test checkpoint: 61/61 passed; tests disabled from normal startup.|
|Nov. 28, 2026|Dossier display and interface foundation developed; persistent dashboard and output log groundwork.|Dossier/research checkpoint: 70 passed, 0 failed. Runtime interface verification remained.|
|Nov. 29, 2026|Department construction, Field Operations, mission selection and assignment, staff availability integration, project tracker and documentation updates.|Construction and assignment testing reported successful; mission reward issue identified; latest work pushed to `dev`.|

---

## 14. Accuracy Notes for Future Updates

This is a living summary, not a substitute for reviewing the source code. When adding to it:

- Mark features as **implemented**, **tested**, or **planned** distinctly.
- Record test counts with the date/checkpoint where they were run.
- Update the anomaly registry only from the authoritative current registry.
- Keep known bugs visible until they are actually resolved and tested.
- Add new milestones to the Update Log as development continues.









