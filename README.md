# 🚀 Welcome to Project & Portfolio!

Joshua Appleman: anomaly//containment (previously briefly know as Chaos Project Agent) (working title)

## **ANOMALY // CONTAINMENT**

_Facility Management Simulation_

You are the director of a classified research facility responsible for monitoring fictional anomalies, managing facility resources, conducting research, and responding to unpredictable incidents.

Every decision affects the facility. Random events can disrupt operations, create new challenges, or provide unexpected opportunities.

# Project & Portfolio 1

### Joshua Appleman

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>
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

My next stand up will go here...

### Week 3

Stay tuned, this stand up is coming soon...

### Week 4

My final stand up...

