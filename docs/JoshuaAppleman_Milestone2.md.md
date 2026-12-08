> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
anomaly//containment
  
**What does your program currently do? (1–3 sentences)**   
anomaly//containment is a C++ console-based management and simulation game in which the player operates a facility responsible for discovering, researching, and containing anomalous entities. Players manage resources, recruit specialized personnel, construct departments, upgrade facility infrastructure, and deploy staff on field operations. The game also incorporates hidden content, narrative communications, and anomaly artwork to encourage exploration.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
- Persistent main menu and facility status dashboard.
    
- Facility resource management, including power, credits, research points, and facility stability.
    
- Government funding based on anomaly stability.
    
- Anomaly registration, containment, maintenance, and stability monitoring.
    
- Anomaly dossiers, research, and artwork viewing.
    
- Six specialized staff classes with individual responsibilities.
    
- Staff recruitment, availability tracking, and project assignments.
    
- Four facility upgrade categories with multiple upgrade levels.
    
- Ten facility departments with construction requirements and prerequisites.
    
- Field Operations with a database of 20 missions across five difficulty levels.
    
- Mission selection, personnel assignment, progression, outcomes, and rewards.
    
- Daily Operations Report and compact resource summary.
    
- Secret Console with incoming communications and archived messages.
    
- Hidden anomaly discovery and narrative interactions involving AX000 and AX008.
    
- Artwork Debug Console for development and testing.
    
- Automated regression testing and scenario simulations.
  
**What is NOT working or incomplete?**   
- Persistent save and load functionality.
    
- Technology development system.
    
- Random facility events and narrative-driven incidents.
    
- Additional anomaly research rewards and gameplay effects.
    
- Skill-based mission proficiency calculations.
    
- Staff roster pagination.
    
- Additional project completion notifications.
    
- More descriptive error messages for unsuccessful project requests.
    
- Continued code refactoring and dependency management.
    
- Additional gameplay balancing and integration testing.  
  
**What feels confusing or messy in your code?**   
As the project has expanded, several classes have accumulated responsibilities that could be separated into smaller, more focused components. Some source files also rely on indirect header dependencies, duplicated formatting logic, and repeated input-validation procedures.

I have started conducting a systematic refactoring process to identify these issues, document them, and resolve them individually without introducing unintended changes to existing gameplay behavior.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
Expanded Facility Management and Personnel Systems
  
**What does this feature do?**   
This feature expands the facility management system by introducing infrastructure upgrades, department construction, specialized personnel, and project assignments.

Players must manage available resources and personnel while meeting construction requirements and department prerequisites. Projects progress over multiple in-game days, and assigned personnel become available again when their projects are completed.

Development completed this week includes:
- Four facility upgrade categories with three levels each.
    
- Ten facility departments.
    
- Department construction prerequisites.
    
- Staff availability and assignment tracking.
    
- Project progression and completion.
    
- Personnel release following project completion.
    
- Integration with daily facility operations.
    
- Construction and upgrade management interfaces.
  
**Why is this feature important?**   
This feature establishes the strategic management foundation of the game. Instead of simply maintaining anomalies, players must make decisions about resource allocation, personnel utilization, infrastructure development, and long-term facility growth.

It also demonstrates object-oriented programming through inheritance, encapsulation, polymorphism, and interactions between multiple classes.
  
---
### Feature 2  
**Name:**   
Field Operations, Anomaly Discovery, and Narrative Expansion
  
**What does this feature do?**   
This feature allows players to deploy personnel on missions outside the facility while continuing to manage internal operations.

Missions have individual staffing requirements, durations, difficulty levels, locations, descriptions, and potential rewards. The system tracks active missions, processes their daily progression, determines outcomes, and distributes rewards.

Development completed this week includes:
- Registration of 20 missions across five difficulty levels.
    
- Paginated Mission Board.
    
- Mission selection and deployment.
    
- Mission Specialist personnel integration.
    
- Active mission tracking.
    
- Mission completion and outcome processing.
    
- Credit and research reward distribution.
    
- Secret Console communications.
    
- Hidden anomaly registration.
    
- Incoming message notifications and message archives.
    
- Expanded anomaly artwork access.
  
**Why is this feature important?**   
Field Operations expands the game beyond internal facility management and introduces additional strategic decisions, uncertainty, and progression opportunities.

The narrative systems also provide opportunities for environmental storytelling and hidden discoveries, helping establish a distinct identity for the game.
  
---
  
### Feature 3 (optional)  
**Name:**   
Code Refactoring, Interface Improvements, and Automated Testing
  
**What does this feature do?**   
This feature improves the organization, reliability, readability, and maintainability of the existing codebase without unnecessarily changing established gameplay behavior.

Development completed this week includes:
  Separating the startup sequence from the main game implementation.
    
- Extracting the Artwork Debug Console into a dedicated component.
    
- Reducing unnecessary header dependencies.
    
- Centralizing anomaly ID formatting.
    
- Improving console cursor positioning.
    
- Implementing a persistent two-panel console interface.
    
- Improving staff assignment displays.
    
- Refining menu navigation and input validation.
    
- Implementing a compact Daily Operations Summary.
    
- Documenting structural and dependency-related refactoring findings.
    
- Conducting automated regression tests and live gameplay verification.
  
**Why is this feature important?**   
As the project becomes larger, maintaining a clean and organized codebase becomes increasingly important. 

Refactoring reduces unnecessary dependencies, improves readability, and makes future development easier. Automated testing helps ensure that structural changes do not unintentionally damage existing functionality.

---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
This development phase includes the creation, expansion, or separation of several classes and components:
FacilityProject     Common foundation for facility construction projects.
FacilityUpgrade     Manages infrastructure upgrade projects.
FacilityDepartmentProject     Manages department construction projects.
Mission     Stores mission information, progression, and outcomes.
MissionDatabase     Maintains the registered mission catalog.
MissionSpecialist     Represents personnel specializing in field operations.
AnomalyResearch     Manages anomaly-related research projects and rewards.
AX000MessageDatabase     Manages narrative communications and archived messages.
StartupSequence     Separates startup presentation from the main game loop.
ArtworkDebugConsole     Provides a dedicated anomaly artwork testing interface.
  
**Will you modify any existing classes? How?**   
- **Game:** Expand menu navigation, player interaction, project management interfaces, narrative systems, and mission deployment.
    
- **Facility:** Expand resource management, daily operations, staff assignments, department construction, upgrade progression, and mission integration.
    
- **Staff:** Improve personnel availability, condition management, specialization behavior, and assignment tracking.
    
- **Anomaly:** Maintain anomaly stability, identification, containment, and research integration.
    
- **Helper:** Consolidate reusable formatting, console operations, input handling, and utility functionality.
    
- **Testing:** Expand regression coverage and verify that existing functionality remains operational throughout development.
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
- `std::vector` for anomaly registries, staff rosters, mission databases, project collections, and message archives.
    
- `std::unique_ptr` for dynamically allocated staff and facility project objects.
    
- Structures for mission assignments, daily operation records, and project progress.
    
- Enumerations for research categories, operation results, and mission outcomes.
    
- Strings for names, descriptions, identifiers, and narrative content.
    
- Boolean values for tracking project completion, department construction, and hidden content.

These structures allow the program to manage multiple interacting systems while maintaining organized data and appropriate object ownership. 
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts →   The startup sequence runs, automated tests execute, and the facility management interface initializes.
2. User chooses →   The player selects an available menu option, such as managing anomalies, recruiting personnel, constructing departments, researching anomalies, launching missions, or advancing the current day.
3. Program responds →   The selected system validates the player's input, checks resource and personnel requirements, performs the requested operation, and displays the result in the appropriate console panel.
4. Loop/next step →   The program returns to the persistent facility interface. When the player advances the day, the facility processes funding, power consumption, anomaly stability, personnel contributions, construction, research, and mission progression.
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
Clearer prompts:   
- Standardize menu headings and selection prompts.
    
- Display available resources and project requirements.
    
- Provide condensed personnel listings.
    
- Clearly identify unavailable or assigned personnel.
    
- Display notifications when new narrative communications become available.
  
Better error handling:   
- Validate numerical and text-based input.
    
- Prevent invalid anomaly, personnel, and mission selections.
    
- Prevent duplicate project assignments.
    
- Check resource requirements before initiating projects.
    
- Prevent construction when prerequisites have not been completed.
    
- Display validation messages in the appropriate console panel.  
  
Improved menu/navigation:   
- Maintain a persistent main menu and facility status dashboard.
    
- Display interactive systems in the right-hand console panel.
    
- Paginate mission listings.
    
- Improve anomaly artwork navigation.
    
- Separate incoming communications from archived messages.
    
- Condense completed department listings.
    
- Improve console refresh behavior to prevent overlapping or duplicated output.
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
The most challenging aspect of this development phase has been maintaining consistency between multiple interconnected gameplay systems while expanding and refactoring the codebase.

For example, personnel assigned to facility construction must not simultaneously be available for field operations. Completed projects must release personnel correctly, and mission outcomes must distribute the appropriate rewards.

Another challenge has been identifying unnecessary dependencies and duplicated code without introducing compilation errors, linker errors, or unintended gameplay changes. 
  
**What is your plan if you get stuck?**   
I will divide complex problems into smaller, independently testable tasks. Before making structural changes, I will identify the affected classes, functions, dependencies, and expected behavior.

After each modification, I will compile the project, execute the automated regression tests, and perform live gameplay verification when necessary.

I will also document unresolved findings rather than attempting to correct every issue simultaneously. This allows me to maintain a stable development environment while gradually improving the codebase.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
My primary goal is to improve my understanding of software architecture, object-oriented programming, dependency management, and systematic code refactoring.

I also want to strengthen my ability to design multiple interacting systems while maintaining clear class responsibilities and reliable program behavior.
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
- Practice inheritance, polymorphism, and encapsulation.
    
- Improve my understanding of pointers and dynamic memory management.
    
- Use smart pointers to manage object ownership.
    
- Separate declarations from implementations.
    
- Identify and eliminate unnecessary dependencies.
    
- Consolidate duplicated functionality.
    
- Document refactoring findings and implementation decisions.
    
- Develop automated regression tests.
    
- Conduct live gameplay verification.
    
- Complete development through small, controlled checkpoints.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
### Completed Development Tasks  

- [x] Expand facility resource management.
    
- [x] Implement facility upgrade progression.
    
- [x] Implement department construction.
    
- [x] Implement department prerequisites.
    
- [x] Integrate staff availability and project assignments.
    
- [x] Implement Field Operations.
    
- [x] Register 20 starter missions.
    
- [x] Implement mission deployment and progression.
    
- [x] Implement mission outcomes and reward distribution.
    
- [x] Implement Daily Operations Summary.
    
- [x] Improve the persistent console interface.
    
- [x] Implement Secret Console communications.
    
- [x] Implement hidden anomaly discovery.
    
- [x] Implement Artwork Debug Console.
    
- [x] Separate startup functionality.
    
- [x] Expand automated regression testing.

### Remaining and Deferred Development Tasks

- [ ] Continue systematic code refactoring and dependency auditing.
    
- [ ] Improve project completion notifications.
    
- [ ] Derive mission proficiency from personnel skill levels.
    
- [ ] Implement staff roster pagination.
    
- [ ] Improve project failure messages.
    
- [ ] Implement random facility events.
    
- [ ] Expand narrative-driven events.
    
- [ ] Implement technology development.
    
- [ ] Implement persistent save and load functionality.
    
- [ ] Conduct additional integration testing and gameplay balancing.

---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> This week represented a significant expansion of anomaly//containment from a basic anomaly management program into a more comprehensive facility management simulation.

My focus extended beyond implementing new features. I also worked on improving the underlying architecture, organizing the codebase, strengthening input validation, and establishing a systematic approach to testing and refactoring.

One of the most important lessons I learned is that adding functionality is only one part of software development. Maintaining existing functionality, managing dependencies, documenting technical decisions, and verifying system interactions are equally important.

Moving forward, I intend to continue developing the project through controlled implementation checkpoints, ensuring that each new feature or structural improvement is tested before proceeding to the next development task.