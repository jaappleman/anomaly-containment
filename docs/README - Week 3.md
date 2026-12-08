# 🚀 Welcome to Project & Portfolio!

Joshua Appleman: anomaly//containment (previously briefly know as Chaos Project Agent) (working title)

## **ANOMALY // CONTAINMENT**

_Facility Management Simulation_

You are the director of a classified research facility responsible for monitoring fictional anomalies, managing facility resources, conducting research, and responding to unpredictable incidents.

Every decision affects the facility. Random events can disrupt operations, create new challenges, or provide unexpected opportunities.

# Project & Portfolio 1

### Joshua Appleman

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

# Week 3 Midweek Check-In | anomaly//containment

## 1. Progress Update

Since last week, I have continued refactoring my project, focusing on input validation, audio integration, and menu transitions. I implemented a centralized `Sound` namespace that allows background music and individual sound effects to play independently.

I have integrated audio feedback throughout the main gameplay interfaces, including valid and invalid inputs, successful and unsuccessful operations, pagination, anomaly maintenance, and artwork selection. I have also implemented background music transitions to establish distinct atmospheres across different systems and improve player immersion.

My primary challenges involved resolving linker errors, managing independent audio channels, and preventing redundant sound effects during interconnected operations. These issues have been addressed, and all standard audio regression checks have passed with zero compilation errors.

My goals for the remainder of this week include:

- Implementing customized Secret Console audio feedback and refining system-specific background music transitions.
    
- Expanding anomaly discovery and collection mechanics.
    
- Implementing random and planned gameplay events to introduce unpredictability and narrative progression.
    
- Continuing to refactor existing code to improve architecture, maintainability, and usability.
    
- Performing additional regression testing as new systems are integrated.
    

## 2. Refactoring Plan

My primary refactoring focus this week is improving input validation consistency, code architecture, and the separation of responsibilities between systems.

I introduced centralized `Sound::PlayAccept()` and `Sound::PlayReject()` functions to reduce duplicated audio playback instructions. I am also keeping audio feedback within interface classes wherever possible to prevent unnecessary dependencies between core gameplay logic and player interactions.

I plan to continue identifying redundant logic, simplifying complex functions, refining class responsibilities, and improving menu navigation and usability. These improvements will help maintain a scalable architecture as anomaly discovery, collection, and event systems are introduced.

## 3. Level Up Goal

My level-up goal this week is improving my understanding of modular system integration and software architecture in C++.

I plan to accomplish this by reviewing technical documentation, practicing centralized function design, examining dependencies between classes, and performing incremental compilation and regression testing after each modification. I also want to strengthen my ability to introduce new gameplay systems without compromising existing functionality.

## 4. Project Feedback

What architectural approaches would you recommend for managing random and planned gameplay events while minimizing dependencies between existing systems and maintaining scalability?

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

