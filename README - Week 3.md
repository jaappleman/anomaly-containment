# 🚀 Welcome to Project & Portfolio!

Joshua Appleman: anomaly//containment (previously briefly know as Chaos Project Agent) (working title)

## **ANOMALY // CONTAINMENT**

_Facility Management Simulation_

You are the director of a classified research facility responsible for monitoring fictional anomalies, managing facility resources, conducting research, and responding to unpredictable incidents.

Every decision affects the facility. Random events can disrupt operations, create new challenges, or provide unexpected opportunities.

# Project & Portfolio 1

### Joshua Appleman

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>## Week 3 Development Plan | anomaly//containment

### 🛠️ 1. Progress Update

Since last week, I have continued expanding, testing, and refining my C++ console-based anomaly containment and facility management game, **anomaly//containment**.

**Completed since last week:**

- Continued refactoring the application to improve class responsibilities, file organization, and maintainability.
    
- Separated ASCII artwork into dedicated implementation files.
    
- Reworked Mission Specialist proficiency to be automatically calculated from staff skill levels rather than requiring manual input.
    
- Implemented staff roster pagination, displaying five staff members per page.
    
- Integrated pagination into staff management interfaces.
    
- Corrected several Field Operations messages that were incorrectly displaying over the left-hand menu and artwork.
    
- Established a stable testing baseline of 80 automated tests with zero failures and 26,000 scenario simulations.
    
- Saved and committed my latest development changes.
    

**Current development objectives for this week:**

- Add dedicated automated tests for staff roster pagination.
    
- Implement facility upgrade and department construction completion notifications within the Daily Operations Summary.
    
- Develop anomaly discovery and collection mechanics that allow players to discover, acquire, register, and contain additional anomalies throughout the campaign.
    
- Integrate newly collected anomalies with existing facility management, containment, research, and anomaly viewer systems.
    
- Implement safeguards to prevent duplicate anomaly discoveries and registrations.
    
- Develop a random event system that introduces beneficial, adverse, and narrative-driven events.
    
- Explore how random events and Field Operations can contribute to anomaly discovery.
    
- Continue improving input validation and console output consistency.
    
- Begin planning the save and load system in preparation for the final development milestone.
    
- Continue updating project documentation, GitHub Issues, and development progress records.
    
- Perform regression testing throughout development to ensure new features do not compromise existing systems.
    

**Bugs and challenges:**

One of my more significant challenges occurred when I moved the ASCII artwork from header files into separate implementation files. This initially resulted in 203 errors, primarily involving unresolved external symbols. I identified and corrected the linkage issues involving functions declared as `static`, successfully restoring the application to zero build errors.

I also encountered conflicts between Windows API macros and the C++ standard library's `std::min()` and `std::max()` functions while implementing pagination. Resolving these issues helped me better understand how preprocessor macros, compilation, and linking affect a multi-file C++ application.

### 🔧 2. Refactoring Plan

My primary refactoring objective this week is to improve the consistency of input validation, console output management, and the separation of responsibilities between gameplay systems and user interfaces.

As the application has grown, some functions still handle multiple responsibilities, including gameplay logic, input validation, and console rendering. There are also older input operations that have not yet been updated to use my shared validation functions.

**Planned refactoring tasks:**

- Identify remaining uses of direct numeric input through `std::cin` and replace them with the shared input validation system where appropriate.
    
- Review larger interface functions and identify opportunities to extract smaller, reusable helper functions.
    
- Reduce duplicated console rendering and cursor positioning logic.
    
- Review header and implementation dependencies to eliminate unnecessary coupling.
    
- Improve naming, comments, and function organization where necessary.
    
- Review existing anomaly registration logic to ensure the new discovery and collection mechanics can reuse existing functionality rather than introduce redundant implementations.
    
- Track refactoring tasks through GitHub Issues.
    
- Compile and perform regression testing after each significant change.
    

My goal is to improve the internal structure of the application without unnecessarily changing its existing gameplay behavior. I want the codebase to remain manageable as additional systems are introduced.

### 🚀 3. Level Up Goal

My level-up goal this week is to improve my understanding of **C++ software architecture and systematic debugging**.

Developing a project of this size has demonstrated how important it is to understand not only how individual functions work, but also how classes, translation units, dependencies, and interacting systems work together.

To improve these skills, I plan to:

- Review C++ documentation regarding linkage, scope, header dependencies, and object ownership.
    
- Practice identifying root causes rather than attempting to resolve cascading errors individually.
    
- Continue studying separation of responsibilities and reusable class design.
    
- Improve my understanding of how multiple gameplay systems can exchange information without becoming unnecessarily dependent on one another.
    
- Expand my automated testing coverage to include boundary conditions, invalid input, duplicate registration prevention, and interactions between gameplay systems.
    
- Make smaller, incremental changes and verify each change before proceeding.
    
- Maintain stable Git commits throughout development so that I have reliable recovery points.
    

### 🎯 End-of-Week Accountability Goals

- [ ]  Complete staff roster pagination testing.
    
- [ ] Implement facility upgrade completion notifications.
    
- [ ] Implement department construction completion notifications.
    
- [ ] Implement anomaly discovery mechanics.
    
- [ ] Implement anomaly collection and registration mechanics.
    
- [ ] Prevent duplicate anomaly discoveries and registrations.
    
- [ ] Integrate collected anomalies with existing facility systems.
    
- [ ] Implement the initial random event system.
    
- [ ] Explore Field Operations and random events as potential anomaly discovery sources.
    
- [ ] Improve input validation consistency.
    
- [ ] Complete additional architectural refactoring.
    
- [ ] Begin save and load system planning.
    
- [ ] Update project documentation and GitHub Issues.
    
- [ ] Complete automated and live regression testing.
    
- [ ] Finish the week with a stable, functional application and zero build errors.


I will reply to this post at the end of the week to evaluate my progress, identify which objectives were completed, document any unexpected challenges, and hold myself accountable for my development goals.
## 📢 Weekly Stand Up (Week 2)

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

☠️ anomaly//containment | Week 2 Mid-Week Development Check-In

### 🚀 1. Progress Update

This week, I continued developing the Facility Staff Management System and refining several existing facility systems. I've also expanded automated testing, improved the player-facing interface, and reevaluated some feature scope to keep development focused on the core gameplay experience.

Completed This Week:

Refined the Facility Staff Roster to display employee ID, name, specialization, skill level, condition, and assignment status in a more compact format.

Added Mission Proficiency to the roster display for Mission Specialists, making their specialized mission-related abilities visible.

Corrected staff ID generation so test-created employees no longer consume IDs intended for actual gameplay. In-game staff IDs now begin with STF-001.

Fixed a staff ID formatting issue where IDs appeared as STF-100 instead of STF-001. The underlying IDs were correct, but persistent stream alignment settings were affecting the displayed output.

Implemented randomized staff skill-level generation based on current facility development, including completed upgrades and department construction. Instead of allowing players to select an employee's skill level directly, the recruitment system generates candidates with varying abilities.

Expanded automated testing for staff management and mission outcome calculations.

Incorporated feedback from last week's check-in by adding an option to skip the initial Facility Terminal boot sequence. The opening sequence retains its timed delays, diagnostic messages, and Foundation-themed initialization, while the skip option makes repeated testing and access to the main console faster.

Reevaluated the scope of the collected Anomaly Database. I decided to simplify the current implementation rather than continue building an elaborate dossier system before the core gameplay loop is established.

Currently Working On:

Refining the staff management interface and improving consistency across console displays.

Reviewing hiring, dismissal, and assignment functionality.

Simplifying the collected Anomaly Database to better support the current project scope.

Testing interactions between existing facility systems.

Next Development Goals:

Develop the Anomaly Discovery and Collection system, allowing players to encounter, discover, and add anomalies to their facility database.

Begin developing the Random Events system to introduce unexpected situations and decisions that can affect facility operations.

Establish interactions between discovered anomalies, random events, facility resources, staff, stability, and overall progression.

Continue expanding automated tests and checking for regressions as new systems are introduced.

Challenge Encountered:

One issue this week involved staff IDs displaying incorrectly as STF-100 instead of STF-001. After investigating, I found that the issue was caused by persistent std::left stream alignment settings affecting the ID formatting. I corrected this by explicitly setting std::right alignment when formatting the numeric portion of the ID, then restoring the appropriate alignment for the remaining roster information.

### 🏗️ 2. Project Progress

#### Facility Staff Management System

The Facility Staff Management System is one of the primary features I've been developing and refining.

The roster now displays:

Unique staff identification numbers.
Employee names and specializations.
Individual skill levels.
Employee condition.
Current assignment status.
Mission Proficiency for Mission Specialists.

The system uses an abstract Staff base class with specialized derived classes for different employee roles. Staff members are managed through a std::vector<std::unique_ptr<Staff>>, allowing different staff types to be stored and managed through a common collection.

#### Dynamic Staff Recruitment and Skill Generation

I changed the hiring system so players no longer select an employee's skill level directly.

Instead, the facility generates potential recruits with randomized skill levels influenced by its current development. Completed facility upgrades and department construction contribute to recruitment potential.

This creates a connection between infrastructure investment and staff quality. Developing the facility can improve the recruitment pool, making hiring part of the larger progression system rather than simply purchasing employees with predetermined attributes.

### Automated Testing Progress
The latest automated testing results:

`========== TEST SUMMARY ==========`
`Tests Passed: 79`
`Tests Failed: 0`
`Scenario Simulations: 50601`
`Total Executions: 50680`
`Overall Result: ALL TESTS PASSED`
`==================================`

The current test suite reports 79 passed tests and 0 failures, alongside 50,601 scenario simulations.

The test count decreased from an earlier version because I removed the dossier-related tests while reevaluating that system's scope. This was an intentional adjustment to keep the test suite focused on the features currently being developed, rather than an indication of failing or lost functionality.

#### Hidden Foundation Terminal

I also implemented a hidden console interface within the main game.

It provides access to an undocumented Foundation internal terminal, giving players a subtle glimpse into deeper lore and internal operations. Its terminology and presentation suggest there are aspects of Foundation operations beyond the currently available facility management systems.

I'm keeping its full purpose undisclosed for now so that its discovery remains part of the experience as development progresses.

#### Anomaly Database: Scope Adjustment

I originally planned a more elaborate dossier system with multiple unlockable information fields for each anomaly.

After working through the design, I decided that this approach was becoming more complicated than necessary before the core gameplay loop was complete.

Rather than abandon the idea, I'm simplifying the current collected Anomaly Database and postponing the expanded dossier system until a later development stage.

I still want to revisit the more detailed version eventually, where it can provide additional immersion and another progression objective through anomaly discovery, research, and information unlocks.

### 🛠️ 3. Usability Improvements

Several changes this week focused on making the game easier to navigate and test.

Compact Staff Roster: Reduced unnecessary headings and dividers while keeping the important employee information visible. This makes the roster easier to read and reduces excessive scrolling.

Startup Skip Option: Added the ability to bypass the Facility Terminal boot sequence based on feedback from last week. The atmospheric startup remains available, but players and testers can reach the main console more quickly.

Improved Staff Information: Added Mission Proficiency to the roster for Mission Specialists, making their specialized role easier to understand.

Input Validation and Error Handling: Continued reviewing user input and system interactions to reduce unexpected behavior and improve reliability.

### 🎯 4. Level Up Goal

My focus this week is improving my understanding of C++ object-oriented architecture, particularly object ownership, class relationships, and choosing the appropriate use of pointers, references, and smart pointers.

Throughout development of anomaly//containment, I've gained practical experience working with abstract classes, inheritance, polymorphism, references, and std::unique_ptr. I've used these concepts extensively in systems such as staff management, facility projects, and mission assignments.

One area I want to strengthen is understanding not just how to implement these concepts, but why a particular approach is appropriate for a given situation. For example, understanding when an object should be passed by reference, when a pointer is appropriate, and when ownership should be transferred using std::unique_ptr.

My plan is to:

Review object ownership and lifetime management in C++.

Practice identifying when to use references, raw pointers, and smart pointers.

Improve my understanding of polymorphism and how abstract base classes interact with derived classes.

Review how classes communicate with one another without becoming unnecessarily dependent on each other's implementations.

Apply these concepts when developing the upcoming Anomaly Discovery and Random Events systems.

My goal is to become more confident designing interconnected systems, making architectural decisions independently, and writing code that is easier to maintain and expand as the project grows.

### 📈 5. Overall Progress and Next Steps

This week involved more than simply adding new functionality. I've also spent time refining existing systems, improving usability, expanding testing, and making decisions about where to focus development effort.

One important takeaway has been recognizing when a feature is becoming too complex for the current stage of the project. Simplifying the Anomaly Database for now allows me to prioritize the core gameplay experience without losing sight of the larger vision.

My next major priorities are Anomaly Discovery and Collection and the Random Events system. These features will introduce more exploration, unpredictability, and meaningful decisions while creating additional connections between facility development, resources, staff, and progression.

The overall goal is to continue building a solid foundation before expanding into more elaborate systems later in development.
<br>

## 📢 Weekly Stand Up (Week 1)

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

### ⚙️ Overview - What I worked on this past week
<br>Class creation: Anomaly and Facility. Abstract base class: Staff, derived class Researcher, Technician, ContainmentSpecialist, SecurityOfficer, MedicalOfficer. I have created the smallest class (Anomaly) first and have progressed to my next class (Facility) which contains a private member vector of Anomaly objects. I then created my base abstract class Staff, using polymorphism and inheritance to create derived classes for the employee types of Researcher, Technician, ContainmentSpecialist, SecurityOfficer, and MedicalOfficer. Each override the performDuty funtion from Staff to call their unique funtions. I will add a vector to Facility to store the hired staff and build the staff management mechanics. I have tested boundaries on my member variables and setters. I am using pointers for the Staff objects and references for the Anomaly objects. I have at least two more classes to create, Events and Game. I want to be able to output the Game class object as a save file at the end of the month and load it to continue the game at a later date without losing any progress.

### 🌵 Challenges - What problems did I have & how I'm addressing them
<br>I know my largest issue will be keeping scope creep in check as I build and develop. As with my text-based RPG, the scope kept growing and growing as I thought of more and more mechanics and concepts to implement into the design. I will keep this is in check my focusing on the core build first to make it strong and functional before getting distracted by all the bright and oh so shineys. However, I am hoping that I can find time to incorporate some of the more interesting and complex game play mechanics and functionality that I've already imagined. Those are bonus options that will be addressed based on time constraints. I will not sacrifice functionality for flash. I probably mean that. I mostly mean that. I will try.

### 🏆 Accomplishments - What is something I "leveled up" on this week
<br>I have created each class from start to finish, testing each function and member variable along the way before moving on to the next. I have tested all the getters, setters, class functions, and calling functions within functions. I have used clamp to set int value boundaries for my private member variables within my classes and tested those set int boundaries for stability in both classes hold true despite trying to set them outside those bounds. I have made great progress toward building a strong foundation that can be 

### 🔮 Next Steps - What I plan to prioritize and do next
<br>My hope for this week is to complete the required base classes, menu, and game loop to make the game functional so that I can use my remaining time to implement game mechanics like ResearchAnomaly and DevelopTech beyond the core mechanic of Contain. I want Contain to be the minimum game experience, not the total experience. I would also like to implement a base Staff class with derived class of employees with unique functions and benefits. User input will be implemented next week so I will build a functional test loop that will autorun to test functionality, cycles, and outputs for now.
# The plan for this week of building a functional foundation to the program:

**Phase 1: Project creation**

Set up the C++ Console App in Visual Studio, establish the folder structure, and initialize GitHub development workflow.

**Phase 2: Class architecture**

Create the first classes (Game, Facility, Anomaly, EventSystem) and separate their responsibilities into `.h` and `.cpp` files.

**Phase 3: Working menu**

Build the main menu, navigation, input validation, and a persistent program loop.

**Phase 4: First simulation mechanics**

Introduce facility stats, a few anomalies and random events, and my first simple functional system.

**Phase 5: GitHub & milestone preparation**

Create Issues, update Project board, commit work progressively, document the project, and prepare Milestone 1 pull request.

### Week 1

 Overview: This week I continued developing my C++ project, Anomaly//Containment. I've implemented and tested several systems, including staff hiring and roster management, anomaly management, research progression, and facility department construction. This last one is a direct application of Jacob's helpful feedback to level Staff and Anomaly, but upgrade Facility. I am actually upgrading Facility in two ways: constructing permanent Departments that will unlock game functionality and new mechanics, and with upgrading Facility systems that will either raise the rate of return or slow the decay caused by daily in-game progression. The benefit applied will be based on the upgrade level for the Facility system that regulates that element. I also expanded the facility system to include department prerequisites, construction timers, staffing requirements, and credit costs. Departments can now be built over time, and completing construction releases assigned staff back to the available pool.

 Challenges: One of my biggest challenges has been figuring out how to structure the different systems so they work together without causing problems in other parts of the game. I've been working with unique_ptr, object ownership, department prerequisites, staff availability, and timed progression. I also recently ran into an issue with mission rewards not being applied correctly when advancing the day, so I'm still investigating how mission progression and rewards interact with the game's daily systems.

 Accomplishments: I've successfully implemented and tested the facility department construction system, including all 10 departments, construction progression, prerequisite unlocks, credit and staffing requirements, and validation to prevent construction when requirements aren't met. I also expanded mission assignment functionality to track staff assignments and availability. Throughout this process, I've continued getting the project to compile successfully while learning more about C++ object management, code organization, and how to build systems that work together.

 Next Steps: I plan to continue expanding Field Operations, including mission deployment, mission progression, and completing the reward system. I also want to continue developing the facility upgrade and department systems, adding more functionality to the game while keeping existing systems stable. As the project gets larger, I want to keep improving the organization of my code and understanding the reasoning behind my design decisions instead of just focusing on getting everything to work.

### Week 2

## ☠️ anomaly//containment | Week 2 Stand-Up

### ⚙️ Overview – What I worked on this past week

Since my mid-week check-in, I've continued developing and integrating the core gameplay systems. I've expanded anomaly discovery and collection, anomaly research, facility upgrades, department construction, staff assignments, and Field Operations. These systems now interact with one another through the daily operations cycle, creating a more cohesive facility management experience.

I've also significantly improved the console interface, including a persistent main menu, dedicated right-hand display panel, compact Daily Operations Summary, and improved menu navigation.

Toward the end of the week, I shifted my focus from feature development to an extensive review and refactoring of my existing code. I've been examining class responsibilities, dependencies, header files, redundant code, and overall project organization to establish a more maintainable foundation.

### 🌵 Challenges – What obstacles I encountered and how I'm addressing them

Scope creep continues to be one of my biggest challenges. As the individual systems become functional, I keep discovering opportunities to connect them and introduce additional gameplay mechanics. I'm addressing this by documenting future features and separating immediate development priorities from long-term goals.

Another challenge has been managing the increasing complexity of my codebase. During refactoring, I encountered issues involving dependencies, function declarations, and linker errors. I'm addressing these through an incremental review process, compiling and performing regression testing after each set of changes to ensure existing functionality is preserved.

### 🏆 Accomplishments – What I leveled up on this week

My level-up goal this week was to strengthen my understanding of C++ object-oriented architecture, particularly pointers, references, smart pointers, object ownership, and class relationships.

I've made significant progress toward that goal. I'm becoming more comfortable understanding not only how these concepts work, but why certain approaches are appropriate in different situations. I've also developed a better understanding of header dependencies, forward declarations, internal and external linkage, and separation of responsibilities.

My testing process has become considerably more structured. My latest regression checkpoint successfully completed 78 automated tests with zero failures and 26,000 scenario simulations. I've also performed live gameplay testing to verify that interconnected systems behave as intended.

One of my biggest accomplishments this week has been recognizing the importance of maintaining the code behind the application, rather than focusing exclusively on adding new functionality.

### 🔮 Next Steps – What I plan to prioritize before Week 3

My immediate priority is to continue the architectural review and refactoring process while preserving existing functionality.

My upcoming development priorities include:

- Completing the Random Events system.
    
- Expanding interactions between anomaly discovery, research, staff, and facility operations.
    
- Refining gameplay balance, progression, and resource management.
    
- Addressing documented structural improvements and outstanding issues.
    
- Continuing automated regression testing and live gameplay testing.
    
- Preparing the application architecture for eventual save and load functionality.
    

My overall goal heading into Week 3 is to build upon a stable, organized, and maintainable foundation. I want to ensure that the systems I've already developed work reliably together before introducing additional layers of complexity.

### Week 3

Stay tuned, this stand up is coming soon...

### Week 4

My final stand up...

