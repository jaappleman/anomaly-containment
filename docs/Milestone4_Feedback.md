# 🚀 Project & Portfolio 1

**Joshua Appleman**  
**anomaly//containment** | COS119  
**Milestone 4 — Final Development & Delivery**  
**Development Period:** Week 4, December 2026  
**Development Focus:** Persistence, system integration, reliability, usability, and final validation

---

## Feedback Integration and Development Decisions

Peer and instructor feedback informed the final development decisions for anomaly//containment. During Milestone 4, I prioritized feedback that strengthened persistence, maintainability, and the reliability of existing gameplay systems. Suggestions that would require substantial new mechanics were documented as future development opportunities rather than introduced immediately before submission.

## Week 4 Peer Feedback

### Jacob DeLong — Achievements and Persistent Player Profiles 

**Feedback received — December 14, 2026:**

- Consider whether achievements can be unlocked only once or can be earned again in each new campaign.
- Distinguish campaign-specific achievement progress from lifetime achievement history.
- Consider a persistent player profile that remains independent of a new campaign's unlock flags.

**Development response:**

Jacob's feedback highlighted an important distinction between persistent campaign state and persistent player-level progression. The current save system preserves the active facility's resources, personnel, anomalies, construction, technologies, missions, and communications. A new campaign deliberately establishes a separate operational timeline after explicit confirmation.

The achievement system and persistent player profiles were not implemented in the final course build. Rather than adding achievement state to the existing campaign save immediately, I identified a future architecture that could separate two forms of persistence:

- **Campaign state:** Achievements and objectives earned during an individual facility timeline.
- **Player profile state:** Lifetime unlock history, cumulative accomplishments, and progression that survives a campaign reset.

This approach would allow new campaigns to recognize achievements independently while retaining a player's historical accomplishments. It also provides a foundation for future multi-campaign progression without conflating game-session state with account-level data.

**Status:** Feedback evaluated; achievement and profile systems deferred to post-course development.

### Dexter Clark — Mission Continuity and Reward Integrity

**Feedback received — December 14, 2026:**

- Recognized the value of requiring explicit confirmation before replacing a continuity record.
- Asked how a mission with one day remaining is completed exactly once after loading a saved campaign.
- Suggested comparing uninterrupted mission completion against completion after a restart, using identical starting conditions.
- Recommended extending restoration tests to verify that previously earned technology benefits remain effective after loading.

**Development response:**

Dexter's feedback reinforced the importance of preserving both progression and completion state, rather than simply saving the facility's visible resource balances.

Mission persistence includes progression, active and completed status, outcome, assignment records, and whether rewards have already been processed. Reward processing rejects missions whose rewards were previously processed, validates assigned personnel, releases returning staff, and applies the appropriate rewards and discovery processing. This prevents normal repeated processing from distributing the same completed mission rewards twice.

The final implementation also preserves technology development progression, unlocked status, and Engineer assignments. Restoration validates saved technology states and assignments before committing the reconstructed registry. Automated regression tests verify that restored active technology projects complete correctly, release personnel, and begin providing passive effects on the following operational day.

Live gameplay verification covered actual campaign restoration, continued mission and construction progression, personnel release, and protection against duplicate reward processing. Automated tests additionally addressed invalid restoration states and preservation of existing valid state when restoration is rejected.

Dexter's proposed paired comparison of uninterrupted and restarted gameplay is a useful model for expanded end-to-end regression testing. Although the related mission and restoration behaviors were tested, I have not documented that exact controlled comparison as a separate executed test.

**Status:** Mission continuity, duplicate-reward protection, and technology restoration implemented and verified; the proposed paired-path test remains a useful additional regression technique.

### Ian Campbell — Anomaly Reference Tools and Future Interface Development

**Feedback received — December 14, 2026:**

- Recognized the professional presentation and integration of personnel management, randomized events, and audio.
- Asked whether the application might eventually move beyond its console interface.
- Suggested an encyclopedia to help players reference the 101 unique anomalies as they discover them.
- Encouraged continued development beyond the course.

**Development response:**

The final build maintains a master catalog of 101 anomaly entries independently of the mutable collection registered with the facility. The collected anomaly registry and artwork viewer allow players to inspect anomalies they have acquired, view their identities and artwork, and monitor containment information.

These interfaces provide a foundation for Ian's suggested encyclopedia while preserving the discovery experience. A more comprehensive encyclopedia, including expanded dossiers and unlockable research information, remains a potential future enhancement rather than a completed feature.

I retained the console interface for the course because it supports the project's atmospheric terminal presentation and allows attention to remain on C++ architecture, system integration, and reliable gameplay. A graphical interface could be evaluated in a future development phase without requiring immediate changes to core simulation behavior, provided the separation between gameplay systems and interface presentation is maintained.

**Status:** Collected-anomaly reference functionality implemented; expanded encyclopedia and potential graphical interface deferred.

## Milestone 3 Instructor Feedback Applied During Week 4

### Kari Asphodel — Reliability, Maintainability, and Persistent Game State

**Feedback received at the conclusion of Milestone 3:**

The instructor recognized the project's integrated gameplay expansion, anomaly discovery, randomized events, emergency broadcasts, interactive guides, audio system, modular organization, documentation, and GitHub workflow. She recommended prioritizing reliability and maintainability in the final milestone, particularly save/load functionality, persistent game state, focused regression testing, and careful integration.

**Development response:**

I made persistence the primary technical objective of Milestone 4 and implemented a dedicated save/load system to reconstruct the active campaign. The final implementation includes:

- Automatic saving after daily operations and before normal shutdown.
- Explicit authorization before replacing an existing campaign.
- Temporary-file-based save replacement and controlled handling of unsuccessful saves.
- Validated reconstruction of resources, registered anomalies, personnel, assignments, construction projects, mission states, research, technologies, and restricted communication states.
- A continuity briefing presenting restored facility activity before gameplay resumes.
- Protection against invalid state transitions and duplicate mission reward processing.

I also strengthened maintainability by centralizing resource adjustment and accounting, expanding reusable pagination, separating technology definitions from mutable development state, protecting non-owning catalog pointers, and keeping communication scheduling separate from presentation.

The final automated diagnostic run reported:

|Diagnostic metric|Result|
|---|--:|
|Automated tests passed|606|
|Automated tests failed|0|
|Deterministic checks|8,960|
|Scenario simulations|127,000|
|Total executions|136,566|

**Overall result: ALL TESTS PASSED.**

Automated checks were complemented by live gameplay validation of campaign restoration, mission results pagination, technology development, personnel assignment release, communication notifications, and automatic saving.

**Status:** Instructor feedback incorporated into the final course build through persistence, state protection, architectural improvements, and focused automated and live validation.

## Carry-Forward Feedback from Earlier Milestones

|Feedback|Final development response|
|---|---|
|Ian Campbell: modular event management and the risk of relying on save-on-exit|Retained independent event processing and implemented automatic saving during daily progression.|
|Andrew Machnik: emergency audio transitions and independent volume controls|Implemented contextual emergency audio transitions with restoration of normal background music. Player-configurable independent volume controls remain deferred.|
|Jacob DeLong: events influenced by gameplay conditions and previous decisions|Retained the ten integrated randomized events; more advanced reactive, conditional, and planned events remain future scope.|
|Kari Asphodel: meaningful GitHub workflow, merge conflicts, and Pull Requests|Continued incremental development, branch-based version control, issue tracking, and deliberate review of changes.|

## Reflection on Feedback Integration

The feedback received throughout the course reinforced the importance of considering both the player's experience and the reliability of the underlying software.

My most valuable lesson was that not every worthwhile suggestion belongs in the current release. Achievements, persistent player profiles, expanded dossiers, a graphical interface, and more reactive narrative systems all offer meaningful opportunities for future growth, but implementing them immediately would increase integration and testing risks.

Instead, I prioritized persistence, maintainability, usability, and the protection of existing gameplay behavior. This allowed me to complete a functional course release while establishing a clear direction for the project's continued development as a portfolio application.

---

_Progress is temporary. Continuity is mandatory._