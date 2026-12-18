# 🚀 Project & Portfolio 1

### Joshua Appleman

# anomaly//containment

_Facility Management Simulation_

## Milestone 4: Final Development & Delivery

**Development Period:** Week 4, December 2026  
**Development Focus:** Persistence, Final System Integration, Refactoring, Validation, and Usability  
**Final Validation Date:** December 18, 2026

> Progress is temporary. Continuity is mandatory.

---
 
## 1. Development Planning

### Reflection

anomaly//containment is an atmospheric C++ console-based facility management simulation. The project combines anomaly containment, personnel management, resource accounting, construction, technology development, field operations, randomized events, and restricted narrative communications within a persistent gameplay experience.

The primary objective of Milestone 4 was to complete and stabilize the existing application, implement campaign persistence, strengthen the use of objects and data structures, address earlier feedback, and prepare the project for final delivery. I also completed additional system integration and usability improvements where they could be implemented and validated within the remaining course schedule.

The final course build provides a functional management simulation. The larger Project Continuity narrative campaign and other planned extensions remain future development rather than requirements for the current release.

### Development Strategy

Milestone 3 established the foundational gameplay systems and a working modular architecture. During the final milestone, I prioritized persistent data management and integration reliability in response to instructor and peer feedback.

My development priorities were:

- Implement and validate campaign save/load and automatic saving.
- Preserve personnel assignments, construction, missions, technologies, and narrative state.
- Complete meaningful improvements to object ownership and data structures.
- Integrate the technology and intelligence mission systems.
- Improve daily operations accounting, menu usability, and communication presentation.
- Perform focused regression testing and live gameplay verification.
- Prepare accurate documentation and evidence for academic delivery.

### Adjustments to the Development Plan

As the final deadline approached, I prioritized a stable course release rather than implementing every planned feature. Expanded historical operational reports, achievements, persistent player profiles, and the full Project Continuity campaign were deferred. The compact daily summary and paginated mission results were completed because they directly improved existing gameplay usability.

I tracked development through GitHub Issues, milestones, commits, Pull Requests, and a project board, validating individual changes before integrating additional functionality.

---

## 2. Refactoring and Code Improvements

A major objective of this milestone was strengthening the application's design rather than only expanding its feature list.

### Separation of Master Definitions and Mutable State

The anomaly and technology catalogs maintain master definitions separately from the facility's mutable gameplay records. The facility owns its registered anomalies and technology development state, allowing an acquired anomaly or developed technology to change without modifying the original catalog definition.

The anomaly catalog maintains non-owning pointers to its master definitions for discovery pools. To guard against invalidating these relationships through unintended object copying or moving, the database explicitly prohibits copying and moving. The technology database also prohibits copying and moving to reinforce clear ownership of the master catalog.

These changes establish more deliberate ownership and object-lifetime boundaries.

### Polymorphism, Smart Pointers, and References

The abstract Staff base class represents shared personnel properties and behavior. Derived classes implement specialization-specific functionality, including the Engineer's technology development contribution.

The facility uses std::unique_ptr to own dynamically allocated staff and construction projects. This supports heterogeneous collections through base-class pointers while giving ownership responsibility to the facility.

Management interfaces and discovery services receive references to the existing facility so that they operate on shared gameplay state rather than accidental copies. Pointer-based lookups allow the application to locate existing objects and reject invalid identities safely.

### Validated State Restoration

Technology restoration provides a concrete example of stronger data-structure design. Instead of immediately modifying live technology records as each saved entry is processed, the restoration function reconstructs and validates temporary collections of technologies and assignments. Only a completely valid reconstruction replaces the current state.

This protects against invalid development progress, conflicting status flags, unregistered technologies, non-Engineer assignments, and duplicate personnel assignments.

### Structured Operational Records and Reusable Utilities

The consolidated DailyOperationsRecord replaces dependence on unrestricted console output with structured information suitable for future reporting. Resource adjustment functions provide an identifiable source for transactions, while shared pagination and navigation utilities avoid unnecessary duplication between interfaces.

These improvements strengthen maintainability, object interaction, and scalability while preserving the player's existing gameplay flow.

---

## 3. Feature Development

### 3.1 Campaign Persistence and Archival Continuity

I implemented a dedicated SaveSystem to preserve and reconstruct the operational state of the facility across application sessions. Saved state includes the current day and facility resources, registered anomalies, personnel and condition, completed upgrades and departments, active construction projects, mission progression and outcomes, personnel assignments, technology development, unlocked technologies, and restricted communication states.

The campaign selection interface supports starting a new game, continuing an existing campaign, and exiting. A replacement campaign requires explicit authorization to protect the existing continuity record.

Automatic saving occurs after daily operations and before normal application shutdown. Temporary-file-based save replacement and validation reduce the risk of losing the existing campaign when a save attempt fails. A failed shutdown save leaves the application running rather than treating unsaved progress as successfully archived.

The C.H.A.O.S. Continuity Briefing displays reconstructed facility resources, personnel, active projects, missions, and unread communications when the player returns. The presentation reinforces the application's theme while providing useful confirmation of restored state.

### 3.2 Facility and Personnel Operations

I improved the interaction between personnel, resource management, and daily operations. The final build supports seven staff specializations, generated skill levels, personnel condition, fatigue, automatic medical treatment, automatic containment maintenance, construction assignments, mission assignments, and Engineer assignments.

Containment Specialists prioritize eligible low-stability anomalies, while Medical Officers prioritize eligible personnel with the lowest condition. Construction and development systems validate requirements and release assigned personnel when work is completed.

The four facility upgrade tracks and ten permanent departments provide a progression structure in which infrastructure unlocks functionality and contributes operational benefits.

### 3.3 Technology Development

I implemented a master technology catalog and an independent facility technology registry. The final course build contains five anomaly technologies:

|Technology|Operational effect|
|---|---|
|AT007 — Cardiac Reactor|Power generation|
|AT012 — Living Map|Facility stability restoration|
|AT017 — Wardstone|Containment enhancement|
|AT030 — Viewing Casket|Research generation|
|AT031 — Slow, steady Connection|Government funding enhancement|

Developing technology requires the Engineering Workshop, sufficient research points, and assigned Engineers. Engineer skill determines development contributions, and the Advanced Development Division can improve those contributions.

Multiple technologies can develop simultaneously with separate personnel assignments. Completed technologies release their Engineers and begin applying passive benefits during the following operational day.

Technology state is preserved across campaign restoration, including incomplete projects and their assignments. Validation rejects invalid or conflicting saved states before replacing the current registry.

### 3.4 Field Operations and Anomaly Discovery

I expanded field operations with intelligence-classified missions and connected them to an independent intelligence discovery pool. The centralized discovery service validates eligibility, evaluates discovery opportunities according to mission outcomes, selects eligible anomalies, and registers independently owned anomaly records within the facility.

The master anomaly catalog contains 101 entries. Standard, intelligence, and narrative discovery pools distinguish intended discovery sources. The final build supports standard and intelligence discoveries; the larger narrative-exclusive acquisition campaign is reserved for future development.

|Master registry discovery category|Definitions|
|---|--:|
|Standard|30|
|Intelligence|50|
|Narrative|17|
|Special|4|
|**Total**|**101**|

The categories were established during Milestone 3. Narrative definitions are reserved for future narrative campaign progression.

Mission processing protects against duplicate rewards and validates assigned personnel before completing their return. Mission results are collected separately from daily summary output so numerous simultaneous completions cannot overwhelm the facility interface.

### 3.5 Daily Operations and Resource Accounting

I introduced a structured DailyOperationsRecord to consolidate operational information and support more detailed future reports.

The accounting system records:

- Opening and closing balances for credits, power, facility stability, and research.
- Government funding components and totals.
- Resource transactions including source, previous balance, requested change, actual change, and resulting balance.
- Anomaly stability changes and associated operational effects.
- Personnel contributions, condition changes, and project activity.
- Closing operational totals and the automatic save result.

The recording lifecycle is protected so closing-state capture cannot occur outside an active operational day, reports cannot finalize prematurely, and manual resource changes after recording closes cannot alter the completed ledger.

The compact daily operations summary remains readable within the right-hand panel. Completed missions are accessible through a separate viewer that uses the same standardized previous-page, next-page, and SPACE return controls as other paginated interfaces.

The detailed historical report presentation was deferred to keep the final course build focused on reliable functionality.

### 3.6 Narrative Communications and Usability

I expanded the restricted terminal with classified records and sixteen titled narrative transmissions from AX000 and AX008. Separate schedules determine when messages become eligible for delivery based on operational days, prior messages being read, and the relevant anomaly unlock requirements.

The communication system maintains read and unread states, archives previously read transmissions, and preserves its status across save/load operations. These transmissions establish personality and narrative atmosphere without requiring the full Project Continuity campaign.

I updated the twelve-page C.H.A.O.S. Operations Guide to reflect the completed gameplay systems. A subtle acrostic clue encourages discovery of the restricted console without explicitly revealing its access command in public documentation.

I also refined personnel-name validation, menu presentation, department prerequisite feedback, mission staffing displays, pagination, audio transitions, and continuity-themed presentation.

---

## 4. Development Requirements

### Completed and Interconnected Gameplay Systems

|Gameplay system|Final course implementation|
|---|---|
|Facility and resource management|Operational|
|Personnel management|Seven specializations, condition, fatigue, and assignments|
|Anomaly containment|Operational, with manual and automatic maintenance|
|Master anomaly registry|101 definitions|
|Facility upgrades|Four upgrade categories|
|Department construction|Ten permanent departments|
|Technology development|Five technologies and Engineer assignments|
|Field operations|Standard and intelligence missions|
|Anomaly acquisition|Standard and intelligence discovery|
|Randomized events|Ten operational events|
|Restricted communications|Sixteen titled narrative transmissions|
|Operations Guide|Twelve interactive pages|
|Daily operations|Compact summary, transaction accounting, and paginated mission results|
|Persistent campaign|Validated saving, automatic saving, and restoration|
|Console usability and audio|Operational|

### Alignment with Milestone 4 Requirements

|Development requirement|Evidence in final course build|
|---|---|
|Appropriate use of objects, pointers, or data structures|Specialized personnel, smart-pointer ownership, shared references, protected master catalogs, independent mutable state, and validated temporary restoration collections.|
|At least one meaningful core-design improvement|Centralized resource accounting, explicit ownership boundaries, and validation before state replacement.|
|Completed core features|Containment, personnel, facility development, technology development, standard and intelligence missions, random events, communications, and persistence.|
|Clear, functional program flow|Persistent main menu, campaign selection, context-specific interfaces, daily progression, validated navigation, and protected shutdown.|
|Usability improvements|Operations Guide, consistent pagination, bounded mission results, contextual feedback, input validation, and continuity briefing.|
|Improved code quality through refactoring|Multi-file organization, separated gameplay and interface responsibilities, reusable utilities, centralized discovery, and structured daily records.|
|Feedback addressed|Persistence and regression priorities implemented; additional peer suggestions evaluated and documented.|
|Testing and validation evidence|Final startup diagnostic results, regression suite, extended gameplay checks, restoration verification, and screenshots.|

The final validation provides strong evidence of functional completion for the course scope. Future feature ideas do not represent completed functionality and remain separate from the submitted build.

---

## 5. Testing and Validation

Final automated system diagnostics recorded on December 18, 2026:

|Diagnostic measure|Result|
|---|--:|
|Automated tests passed|606|
|Automated tests failed|0|
|Deterministic checks|8,960|
|Scenario simulations|127,000|
|Total executions|136,566|

**Overall result: ALL TESTS PASSED.**

The final technology regression suite contributed 59 additional tests, increasing the previous baseline from 547 to 606 passing tests. The diagnostic total includes automated test results, deterministic checks, and scenario simulations; it is not a count of 136,566 separate unit tests.

Focused regression testing covered resource management, operational recording boundaries, anomaly stability and discovery, specialized personnel, construction, narrative communications, intelligence missions, technology development, assignment validation, restoration, and passive benefit activation.

### Live Gameplay Verification

Automated checks were complemented by live gameplay testing, including:

- Successful compilation and application startup.
- Restoring an advanced campaign with registered anomalies and personnel, active construction, active missions, and unread communications.
- Continued progression and automatic saving after advancing the operational day.
- Mission result pagination using standardized navigation.
- Standard and intelligence mission functionality and anomaly discovery.
- Simultaneous and staggered technology projects, unlocks, Engineer release, and passive benefits.
- AX000-only and AX008-only notifications, archive behavior, and communication persistence.
- Invalid selections, input-validation feedback, and SPACE return navigation.
- Controlled save-failure handling and continued operation.

A final continuity briefing confirmed restoration on operational Day 92 with 18 registered anomalies, 35 personnel, one active department project, two active field missions, and two unread communications. The startup diagnostic baseline remained at 606 passing tests with zero failures.

Final gameplay and validation screenshots are collected as repository evidence. The successful compilation screenshot, main console view, major gameplay features, and restored campaign should be included in the repository's images directory for the final delivery.

The results demonstrate the behaviors exercised by the completed tests and live sessions, rather than guaranteeing that every possible gameplay scenario is defect-free.

---

## 6. Development Challenges and Learning Outcomes

At the beginning of the course, my goal was to build a functional class-based console application. As development continued, I learned that the complexity of interactions between objects was often a greater challenge than implementing an isolated feature.

I used GitHub Issues, milestones, descriptive commits, development branches, Pull Requests, and a project board to divide development into manageable objectives. Incremental implementation, compilation, refactoring, and regression testing helped identify issues before introducing additional dependencies.

The most important improvement in my development approach was learning to think about software architecture, object ownership, system boundaries, and validated state rather than only individual features. Persistence was particularly valuable because it required me to understand how nearly every gameplay system interacts with the rest of the application.

I am proud of the interconnected functionality, thematic console experience, and testing coverage achieved within four weeks. If I began the project again, I would establish persistence, regression testing, and content-definition boundaries earlier to reduce the complexity of later integration.

### Feedback Integration

Instructor and peer feedback significantly influenced my priorities for Milestone 4.

Kari Asphodel's Milestone 3 feedback emphasized reliability and maintainability, particularly persistent game state, careful integration, and focused regression testing. I responded by implementing campaign persistence, validating reconstructed state, centralizing operational resource changes, strengthening object ownership boundaries, and expanding the automated regression suite.

Dexter Clark's Week 4 feedback reinforced the need to protect progression and rewards after campaign restoration. Mission reward processing, personnel release, and saved technology state received focused validation. His suggestion to compare identical uninterrupted and restarted mission paths remains a useful additional controlled end-to-end test.

Ian Campbell suggested an anomaly encyclopedia and considered a possible future graphical interface. The existing collected anomaly registry and artwork viewer provide a foundation for expanded reference functionality. I retained the console presentation for the final course build and deferred a more comprehensive encyclopedia and graphical interface.

Jacob DeLong suggested differentiating achievements earned in individual campaigns from lifetime player achievements. I identified a potential architecture separating campaign persistence from a future player profile. Achievements and player profiles were intentionally deferred rather than introduced during final stabilization.

Additional feedback on modular event architecture, emergency audio transitions, input handling, startup navigation, and GitHub workflow was incorporated throughout the earlier milestones and final development.

A separate Milestone 4 feedback document records these responses and deferred suggestions in greater detail.

---

## 7. Future Development Plan

I intend to continue developing anomaly//containment beyond this course. Planned improvements include:

- Full Project Continuity narrative progression and Continuity Engine development.
- Independent campaign storylines, event-driven narrative triggers, branching decisions, and anomaly-dependent consequences.
- Expanded anomaly dossiers, technology definitions, historical operational reporting, and reactive events.
- Data-driven content definitions and external artwork assets.
- A persistent player profile and achievement system supporting lifetime and campaign-specific progression.
- Versioned save compatibility, backup and recovery improvements, and additional end-to-end regression scenarios.
- Continued user-interface refinement and evaluation of a graphical presentation.

These features are recorded as future work so that the final course build remains focused on validated functionality.

---

## 8. Milestone Conclusion

Milestone 4 brought anomaly//containment from an expanding prototype to a functional, persistent facility management simulation with integrated gameplay systems and a substantial automated regression suite.

The final course build demonstrates my growth in C++ programming, object-oriented architecture, pointer and reference usage, data structures, defensive programming, debugging, testing, and project management. It establishes a maintainable foundation for continued development beyond the course.

**Milestone 4 Development Status:** Complete for the course scope.

**Next Phase:** Final delivery, followed by continued portfolio development.

### Development References

- [Repository](https://github.com/jaappleman/anomaly-containment)
- [GitHub Projects board](https://github.com/users/jaappleman/projects/1)
- [Issues](https://github.com/jaappleman/anomaly-containment/issues)
- [Pull Requests](https://github.com/jaappleman/anomaly-containment/pulls)
- [Week 4 original progress post](https://discordapp.com/channels/446669518593327105/1581289916715892806/1581289916715892806)

The original mid-week progress record remains a dated historical snapshot. The final stand-up, peer participation screenshots, and Showcase submission are separate course deliverables. Final repository publication and academic submission are not asserted by this development report.

---

**The facility must persist.**