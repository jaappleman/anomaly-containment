# 🚀  Project & Portfolio 1

### Joshua Appleman

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

# anomaly//containment

## Milestone 3: Expanding Your Program

**Development Period:** Week 3  
**Development Focus:** Feature Expansion, Refactoring, System Integration, and Usability

---
# COS119 | Project Stand-Up & Peer Feedback

- Student: Joshua Appleman
- Week: 3
- Generated: 2026-12-12T02:06:43.316Z

Discord links are student-provided participation references, not archived messages. Verify during the active term; links may expire.

## Peer response 1
- Message: https://discordapp.com/channels/446669518593327105/1579881899218968607/1580262698820571167

## Peer response 2
- Message: https://discordapp.com/channels/446669518593327105/1580243151694594168/1580264730449154099

## End-of-week stand-up
https://discordapp.com/channels/446669518593327105/1579779163433340999/1581126771443769537


----
## Week 3 | Final Project Stand-Up

### ⚙️ Overview

This week, I focused on expanding anomaly//containment through gameplay development, modular system integration, refactoring, and user experience improvements. My primary objectives were completing audio integration, implementing anomaly discovery and acquisition, introducing randomized operational events, and improving the consistency of the application's interfaces.

### 🛠️ Improvements

- Completed independent background music and sound effect integration.
    
- Expanded the master anomaly registry to 101 unique entries.
    
- Implemented mission-based anomaly discovery and acquisition.
    
- Introduced ten randomized operational events with beneficial and detrimental consequences.
    
- Developed a dedicated emergency broadcast interface with customized audio transitions.
    
- Redesigned the Secret Console and restricted communications interfaces.
    
- Implemented a nine-page interactive C.H.A.O.S. Operations Guide.
    
- Standardized menu navigation, pagination, and input handling.
    
- Reduced duplicated logic and improved separation of responsibilities between gameplay and interface systems.
    
- Streamlined regression testing to prioritize essential functionality and live gameplay verification.
    

### 🌵 Challenges

My primary challenges involved resolving linker errors, managing independent audio channels, integrating new gameplay systems without disrupting existing functionality, and managing the increasing complexity of regression testing.

I addressed these challenges through centralized functionality, modular design, incremental compilation, focused regression testing, and live gameplay verification.

This process strengthened my understanding of software architecture and reinforced the importance of balancing development complexity with maintainability.

### 💬 Feedback

I received valuable feedback from my classmates and instructor that influenced both my development decisions this week and my plans for future improvements.

**Ian Campbell** suggested separating event management from existing gameplay systems to improve scalability. I incorporated this architectural principle into my randomized event implementation by keeping event processing distinct from interface presentation and integrating event consequences through existing facility functionality. His concerns regarding unexpected application termination also encouraged me to reconsider my original save-on-exit approach and evaluate automatic saving during Week 4.

**Andrew Machnik** raised an important question regarding audio transitions during unexpected gameplay events. I addressed this by implementing a dedicated emergency broadcast sequence that interrupts normal presentation, plays contextual emergency audio, and restores the normal background music after the player acknowledges the event. His suggestion regarding independent volume controls remains a potential future usability improvement.

**Jacob DeLong** recommended developing reactive events influenced by existing gameplay conditions. My initial implementation establishes a foundation through ten randomized events that directly affect facility resources, research, and stability. Future development could expand this system to include conditional events influenced by registered anomalies, previous player decisions, facility conditions, and operational progression.

**Kari Asphodel** provided feedback regarding my GitHub workflow and understanding of merge conflicts and Pull Requests. I strengthened my understanding that merge conflicts occur when branches introduce competing changes to the same section of code and that Pull Requests propose changes for review before merging. I will continue applying this understanding through incremental commits, branch management, and careful review of my final Milestone 3 Pull Request.

### 🔮 Next Steps

My primary objective for Week 4 is implementing persistent save and load functionality.

I plan to focus on preserving facility resources, registered anomalies, personnel, active projects, missions, research progression, and narrative state. I will also evaluate automatic saving at appropriate gameplay checkpoints to reduce the potential loss of progress following unexpected application termination.

Once persistence is implemented, my remaining priorities will be final gameplay integration, balancing, regression testing, documentation, and submission preparation.

----



# COS119 | Mid-Week Progress Check

- Student: Joshua Appleman
- Week: 3
- Generated: 2026-12-12T02:03:20.784Z

Discord links are student-provided participation references, not archived messages. Verify during the active term; links may expire.

## Development links
- Repository: https://github.com/jaappleman/anomaly-containment
- Project board: https://github.com/users/jaappleman/projects/1

Project board status is not automatically retrieved.

## Discord progress post link
https://discordapp.com/channels/446669518593327105/1579779163433340999/1579779163433340999

## GitHub snapshot
Retrieved: 2026-12-12T02:03:21.825Z
Recent records, not a complete weekly activity count.

### Recent commits (up to 20)
- ca5368a | 2026-12-06T23:27:56Z | Merge pull request #61 from jaappleman/dev Milestone 2 | https://github.com/jaappleman/anomaly-containment/commit/ca5368afd057636aab4dd3d0aa4ca992c1ef56e5
- eebe467 | 2026-12-06T23:19:48Z | ReadME MD with Wee2 stand up | https://github.com/jaappleman/anomaly-containment/commit/eebe4674bab6e3ce3d823f000f468f0e8b93267d
- 627a08a | 2026-12-05T17:55:45Z | Usability improvements to menus, test suite formatting, debug mode created to view large artwork in console before implementation | https://github.com/jaappleman/anomaly-containment/commit/627a08a798a073e3d0e13ea1396872a584f43231
- 6d85e6b | 2026-12-04T20:16:29Z | Refactor, debug | https://github.com/jaappleman/anomaly-containment/commit/6d85e6b98102a61b9cc825337f09ce58740909dc
- e69d923 | 2026-12-04T15:22:11Z | Format to new persistent menu with output display for remaining menu functions, secret terminal console maintains an independent menu structure, message system added with archive and notifications to main menu | https://github.com/jaappleman/anomaly-containment/commit/e69d92305e11276068914ab53f0112e09fcad317
- 8807b8e | 2026-12-03T23:47:51Z | Persistent menu on left with output to a window on the right, menu options 1, 2, 4-7, 9-10. Input validation and error messages for invalid input. | https://github.com/jaappleman/anomaly-containment/commit/8807b8e88674bc8f01e488a843b5fcf529669db7
- 09f2aa1 | 2026-12-03T13:29:03Z | User interface improvements to displays and menus, connecting class behavior to adjust member fields based on relationships | https://github.com/jaappleman/anomaly-containment/commit/09f2aa10dfa84d637ef092529cef9b1a80802df4
- 4609a40 | 2026-12-02T13:21:34Z | Created system to autogenerate skill level for new hires based on Facility upgrades and random number generator, condensed Staff displays | https://github.com/jaappleman/anomaly-containment/commit/4609a409be9e867ccbb600c441dd609dff2d4078
- 86bd58f | 2026-12-01T18:38:42Z | Refactor overly complex dossier system with unlocking fields rolled back, implementing basic Anomaly objects instead | https://github.com/jaappleman/anomaly-containment/commit/86bd58fd2c432d272a8941e9b871ca4d4ea82580
- ddfa403 | 2026-11-30T22:03:08Z | Merge branch 'dev' of https://github.com/jaappleman/anomaly-containment into dev | https://github.com/jaappleman/anomaly-containment/commit/ddfa403be5ab523590984e15fb305c4d7ff5f968
- eaf2263 | 2026-11-30T22:01:04Z | Loading screen bypass (press any key) implemented from instructor suggestions | https://github.com/jaappleman/anomaly-containment/commit/eaf2263fee03436803de6d36b49c29faf1ecae89
- d4bb6d0 | 2026-11-30T13:53:30Z | Merge pull request #51 from jaappleman/dev Milestone 1 | https://github.com/jaappleman/anomaly-containment/commit/d4bb6d0e84c39835f44c76339147767e2a54a0cd
- 826ca43 | 2026-11-30T13:52:11Z | Merge branch 'main' into dev | https://github.com/jaappleman/anomaly-containment/commit/826ca436ec31827f2c2b5a44c6f1f272c1e7531c
- 4817c1e | 2026-11-30T13:35:18Z | Visual adjustments to menu formatting and StartingSequence, final save and push before starting Week 2 | https://github.com/jaappleman/anomaly-containment/commit/4817c1e27bbd6e47b6116fab0e737367f738c641
- 6309d8c | 2026-11-30T09:40:22Z | Mission Specialist added to Staff, new startup sequence mock boot screen created, quality of life improvements to menu and automated tests | https://github.com/jaappleman/anomaly-containment/commit/6309d8cd8e9494a70f8a23810729de251d9d91b8
- b4aff18 | 2026-11-29T14:37:07Z | FacilityUpgrade implemented, unlocking Field Operations menu and functionality, Mission system created with 3 Mission initialized at Game creation via Game constructor | https://github.com/jaappleman/anomaly-containment/commit/b4aff18151108438ed081f8fa6fe9abd23800c2e
- f23291c | 2026-11-28T23:14:14Z | Index for Subject A-E and SubjectIcon A-E to link ASCII artwork to Anomaly ID, created A-E pages for both to store galleries for access | https://github.com/jaappleman/anomaly-containment/commit/f23291c1731a9d5ba61464ba15e4307453887323
- 674b791 | 2026-11-28T22:21:45Z | Anomaly Upgrade derived from Facility Project, abstract Facility Project with pure virtual advanceProject function, 40 Anomaly, unlockable dossier mechanic, ResearchAnomaly implemented | https://github.com/jaappleman/anomaly-containment/commit/674b791ca907d12a5b744ca02d611fe0c53dbaf8
- fac2633 | 2026-11-27T03:48:11Z | Facility Project base with derived Facility Upgrade, refactor to split Facility between 4 cpp, 20 anomaly briefs in Subject, tests moved to Testing namespace, organization and clean up of all headers and cpp | https://github.com/jaappleman/anomaly-containment/commit/fac263303ad01eea61749aabf4b66b19e5a25967
- a6e7042 | 2026-11-26T01:04:36Z | Created a functional menu with a switch to create gameplay loop with validated user input, connected class functions to menu options | https://github.com/jaappleman/anomaly-containment/commit/a6e7042181c39f3035c9d2d3dfbabcfb7a3c037d

### Recent issues (up to 50 records, excluding PRs)
- #71 | closed | Update game guide with anomaly discovery and add to main menu in place of Campaign mode (future game mode) | Updated 2026-12-10T14:22:02Z | https://github.com/jaappleman/anomaly-containment/issues/71
- #70 | open | Implement new start, load, and continue options in main menu | Updated 2026-12-10T08:28:23Z | https://github.com/jaappleman/anomaly-containment/issues/70
- #69 | open | Implement auto save on exit and advanceDay | Updated 2026-12-10T08:26:20Z | https://github.com/jaappleman/anomaly-containment/issues/69
- #68 | open | Create load function to read in data from save file to restore Game | Updated 2026-12-10T08:24:56Z | https://github.com/jaappleman/anomaly-containment/issues/68
- #67 | open | Create save function to write data out to file to preserve Game | Updated 2026-12-10T08:25:39Z | https://github.com/jaappleman/anomaly-containment/issues/67
- #66 | closed | Create individual Anomaly pools for standard, Intelligence, and narrative discovery, but maintain complete database of all Anomaly | Updated 2026-12-09T10:18:47Z | https://github.com/jaappleman/anomaly-containment/issues/66
- #65 | closed | Refactor all input validation to include sound output | Updated 2026-12-08T08:32:55Z | https://github.com/jaappleman/anomaly-containment/issues/65
- #64 | closed | Add sound effects to input validation, unlocks, and notifications | Updated 2026-12-08T08:32:52Z | https://github.com/jaappleman/anomaly-containment/issues/64
- #63 | closed | Add background music to startup sequence, main menu, and secret console | Updated 2026-12-08T02:21:16Z | https://github.com/jaappleman/anomaly-containment/issues/63
- #62 | closed | Create sound class for sound effect and music loop playback functionality | Updated 2026-12-08T02:19:58Z | https://github.com/jaappleman/anomaly-containment/issues/62
- #60 | closed | Implemented secret console terminal message notifications and read message archive. | Updated 2026-12-04T13:45:58Z | https://github.com/jaappleman/anomaly-containment/issues/60
- #59 | closed | Implement ten RandomEvent (5 beneficial, 5 detrimental) | Updated 2026-12-10T17:34:47Z | https://github.com/jaappleman/anomaly-containment/issues/59
- #58 | closed | Created system to assign random skill level to new hires based on current Facility upgrade levels and random number generator for balance and randomness | Updated 2026-12-02T13:23:23Z | https://github.com/jaappleman/anomaly-containment/issues/58
- #57 | closed | DO FIRST Type "chaos" (any variation) into the main menu choice selection | Updated 2026-12-06T14:02:55Z | https://github.com/jaappleman/anomaly-containment/issues/57
- #56 | closed | Type "drawthefinalcard" (any variation without spaces) into the main menu choice selection | Updated 2026-12-07T13:52:18Z | https://github.com/jaappleman/anomaly-containment/issues/56
- #55 | open | Refactoring Dossier system, implementing basic info Anomaly system instead | Updated 2026-12-11T22:26:52Z | https://github.com/jaappleman/anomaly-containment/issues/55
- #54 | closed | Refactor AnomalyDatabase to store the master Anomaly archive, scrapping overly complex dossier system with unlockable fields | Updated 2026-12-02T10:50:42Z | https://github.com/jaappleman/anomaly-containment/issues/54
- #53 | closed | Secret console accessible from game main menu (prompt: chaos, CHAOS, cHaOs, Chaos, etc) | Updated 2026-12-02T10:50:53Z | https://github.com/jaappleman/anomaly-containment/issues/53
- #52 | closed | Loading screen bypass (press any key) from instructor feedback | Updated 2026-12-02T10:51:11Z | https://github.com/jaappleman/anomaly-containment/issues/52
- #50 | closed | Create new Staff derived class of Mission Specialist | Updated 2026-12-02T10:51:01Z | https://github.com/jaappleman/anomaly-containment/issues/50
- #49 | closed | Create 10 starter Mission | Updated 2026-12-02T23:48:45Z | https://github.com/jaappleman/anomaly-containment/issues/49
- #48 | closed | Mission class created for Field Operations unlocked functionality | Updated 2026-12-02T10:59:39Z | https://github.com/jaappleman/anomaly-containment/issues/48
- #47 | closed | Field Operations menu unlocked from Field Operations department completion | Updated 2026-12-02T10:59:27Z | https://github.com/jaappleman/anomaly-containment/issues/47
- #46 | closed | Set prerequisites for Facility Department upgrades: cost, staff, pre-requisite department completion for unlock | Updated 2026-12-02T10:59:17Z | https://github.com/jaappleman/anomaly-containment/issues/46
- #45 | closed | Permanent Facility Department Upgrades added to Facility Project to unlock additional game mechanics (10 permanent departments to unlock) | Updated 2026-12-02T10:58:49Z | https://github.com/jaappleman/anomaly-containment/issues/45
- #44 | closed | Create a fixed console menu, status, and output layout with dedicated frames updated in console based on player input and selection | Updated 2026-12-04T13:42:48Z | https://github.com/jaappleman/anomaly-containment/issues/44
- #43 | closed | Anomaly discovery from standard Mission implemented | Updated 2026-12-10T08:18:35Z | https://github.com/jaappleman/anomaly-containment/issues/43
- #42 | open | Anomaly discovery from Intelligence investigation implemented | Updated 2026-12-10T08:22:45Z | https://github.com/jaappleman/anomaly-containment/issues/42
- #41 | open | Energy, Material, Device, Weapon, Bio, and Intelligence Tech derived classes | Updated 2026-12-02T11:03:58Z | https://github.com/jaappleman/anomaly-containment/issues/41
- #40 | open | Abstract Field Operation class, derived Investigation and Containment Operation | Updated 2026-12-06T14:01:38Z | https://github.com/jaappleman/anomaly-containment/issues/40
- #39 | closed | Increase Anomaly database to 100 current subjects (basic info) | Updated 2026-12-06T14:00:58Z | https://github.com/jaappleman/anomaly-containment/issues/39
- #38 | closed | Increase Anomaly database to 80 current subjects (basic info) | Updated 2026-12-02T23:49:17Z | https://github.com/jaappleman/anomaly-containment/issues/38
- #37 | closed | Increase Anomaly database to 60 current subjects (basic info) | Updated 2026-12-02T23:49:19Z | https://github.com/jaappleman/anomaly-containment/issues/37
- #36 | open | Detailed unlockable dossiers for 100 Anomaly | Updated 2026-12-11T22:26:59Z | https://github.com/jaappleman/anomaly-containment/issues/36
- #35 | open | Detailed unlockable dossiers for 80 Anomaly | Updated 2026-12-11T22:27:06Z | https://github.com/jaappleman/anomaly-containment/issues/35
- #34 | open | Detailed unlockable dossiers for 60 Anomaly | Updated 2026-12-11T22:27:12Z | https://github.com/jaappleman/anomaly-containment/issues/34
- #33 | open | Detailed unlockable dossiers for 40 Anomaly | Updated 2026-12-11T22:27:16Z | https://github.com/jaappleman/anomaly-containment/issues/33
- #32 | open | Detailed unlockable dossiers for 20 Anomaly | Updated 2026-12-11T22:27:22Z | https://github.com/jaappleman/anomaly-containment/issues/32
- #31 | open | Create Tech Development derived class from Facility Project | Updated 2026-12-10T08:23:14Z | https://github.com/jaappleman/anomaly-containment/issues/31
- #30 | closed | Increase Anomaly database to 40 current subjects (basic info) | Updated 2026-12-02T10:59:54Z | https://github.com/jaappleman/anomaly-containment/issues/30
- #29 | open | Research to unlock Tech development | Updated 2026-12-10T08:23:22Z | https://github.com/jaappleman/anomaly-containment/issues/29
- #28 | open | Create Anomaly databases for standard, Intelligence, and narrative discovery. Maintain full and collected databases separately. | Updated 2026-12-08T11:01:21Z | https://github.com/jaappleman/anomaly-containment/issues/28
- #27 | open | Research to unlock Facility benefits | Updated 2026-12-04T00:10:10Z | https://github.com/jaappleman/anomaly-containment/issues/27
- #26 | closed | Research to unlock Anomaly dossier information | Updated 2026-12-02T10:58:27Z | https://github.com/jaappleman/anomaly-containment/issues/26
- #25 | closed | Create AnomalyDossier and AnomalyDatabase to control and organize the info in Anomaly class and Subject namespace | Updated 2026-12-02T10:51:21Z | https://github.com/jaappleman/anomaly-containment/issues/25
- #24 | closed | Create Anomaly database with 20 current subjects (basic info) | Updated 2026-12-02T11:02:16Z | https://github.com/jaappleman/anomaly-containment/issues/24
- #23 | closed | Create Anomaly classification system | Updated 2026-12-02T11:01:31Z | https://github.com/jaappleman/anomaly-containment/issues/23
- #22 | closed | Create 10 additional anomaly records | Updated 2026-12-02T11:01:42Z | https://github.com/jaappleman/anomaly-containment/issues/22

### Recent pull requests (up to 20)
- #61 | closed | Milestone 2 | Updated 2026-12-06T23:27:57Z | https://github.com/jaappleman/anomaly-containment/pull/61
- #51 | closed | Milestone 1 | Updated 2026-12-02T10:58:00Z | https://github.com/jaappleman/anomaly-containment/pull/51




