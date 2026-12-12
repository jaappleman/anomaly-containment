# 🚀 Welcome to Project & Portfolio!

Joshua Appleman: anomaly//containment (previously briefly know as Chaos Project Agent) (working title)

## **ANOMALY // CONTAINMENT**

_Facility Management Simulation_

You are the director of a classified research facility responsible for monitoring fictional anomalies, managing facility resources, conducting research, and responding to unpredictable incidents.

Every decision affects the facility. Random events can disrupt operations, create new challenges, or provide unexpected opportunities.

# Project & Portfolio 1

### Joshua Appleman

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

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

Coming soon...

### Week 3

Stay tuned, this stand up is coming soon...

### Week 4

My final stand up...

