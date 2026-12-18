

# 🚀 Welcome to Project & Portfolio! [reposted from Githib after accidental deletion from my local drive]

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#-welcome-to-project--portfolio)

Joshua Appleman: anomaly//containment (previously briefly know as Chaos Project Agent) (working title)

## **ANOMALY // CONTAINMENT**

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#anomaly--containment)

_Facility Management Simulation_

You are the director of a classified research facility responsible for monitoring fictional anomalies, managing facility resources, conducting research, and responding to unpredictable incidents.

Every decision affects the facility. Random events can disrupt operations, create new challenges, or provide unexpected opportunities.

# 🚀 Project & Portfolio 1

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#--project--portfolio-1)

### Joshua Appleman

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#joshua-appleman)

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

# anomaly//containment

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#anomalycontainment)

## Milestone 3: Expanding Your Program

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#milestone-3-expanding-your-program)

**Development Period:** Week 3  
**Development Focus:** Feature Expansion, Refactoring, System Integration, and Usability

---

## 1. Development Planning

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#1-development-planning)

### Reflection

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#reflection)

During the previous milestones, I established the foundational systems for anomaly//containment, including facility management, personnel administration, anomaly containment, facility upgrades, department construction, research, and Field Operations.

As these systems became increasingly interconnected, development required additional attention to class dependencies, shared application state, input validation, and regression testing.

Some of the primary challenges affecting development efficiency included:

- Increasing complexity between interconnected gameplay systems.
    
- Linker errors during code organization and refactoring.
    
- Managing independent audio playback channels.
    
- Maintaining consistent console interface behavior.
    
- Increasing regression testing and documentation overhead.
    

### Development Strategy

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#development-strategy)

For Milestone 3, I prioritized completing meaningful gameplay functionality before transitioning toward persistent data management during Milestone 4.

My development priorities included:

- Completing audio integration.
    
- Expanding anomaly discovery and acquisition.
    
- Implementing randomized operational events.
    
- Improving restricted communications and narrative presentation.
    
- Refining menu navigation and usability.
    
- Improving existing code through incremental refactoring.
    
- Maintaining application stability through frequent testing.
    

### Adjustments to the Development Plan

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#adjustments-to-the-development-plan)

As development progressed, I recognized that the growing complexity of the application required a more sustainable development workflow.

I reduced the scope of extensive regression testing and adopted a more focused approach involving individual modifications, compilation, essential regression checks, and live gameplay verification.

Additional research, technology development, intelligence operations, and expanded narrative systems were identified as opportunities for continued development rather than immediate requirements for the current milestone.

This adjustment allowed me to prioritize functional gameplay and prepare for the implementation of save and load functionality during Milestone 4.

---

## 2. Refactoring and Code Improvements

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#2-refactoring-and-code-improvements)

Refactoring was performed incrementally throughout Milestone 3 to improve code organization, maintainability, and consistency without unnecessarily changing existing gameplay behavior.

### Centralized Audio Management

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#centralized-audio-management)

Expanded the `Sound` namespace to centralize audio playback and reduce duplicated implementation logic.

Reusable functions, including `Sound::PlayAccept()` and `Sound::PlayReject()`, provide consistent feedback across gameplay interfaces.

Independent music and sound effect playback also allows contextual audio effects to occur without interrupting background music.

### Input Validation and Menu Navigation

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#input-validation-and-menu-navigation)

Centralized reusable input handling through helper functions, including:

- `Helper::ReadMenuInput()`
    
- `Helper::ReadMenuChoice()`
    

These functions improve consistency across gameplay interfaces and reduce repeated input validation logic.

Additional improvements include standardized pagination, immediate SPACE-key menu exits, and consistent invalid-selection feedback.

### Separation of Responsibilities

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#separation-of-responsibilities)

Continued refining the separation between gameplay logic and interface presentation.

Core gameplay classes manage application state and operational behavior, while interface classes manage player interaction, console presentation, navigation, and contextual audio feedback.

This approach reduces unnecessary dependencies and improves maintainability.

### Code Organization

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#code-organization)

Additional refactoring efforts included:

- Reviewing header and implementation dependencies.
    
- Improving the organization of reusable functionality.
    
- Reducing duplicated audio and interface logic.
    
- Simplifying interconnected operational workflows.
    
- Maintaining descriptive function and variable names.
    
- Preserving modular `.h` and `.cpp` file organization.
    

### Development Workflow

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#development-workflow)

Refactoring was performed incrementally alongside feature development.

Changes were followed by compilation, focused testing, and live gameplay verification before progressing to additional modifications.

---

## 3. Feature Development

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#3-feature-development)

### 3.1 Audio Integration

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#31-audio-integration)

Completed the integration of independent background music and sound effects throughout the application.

Implemented audio functionality includes:

- Startup and shutdown audio.
    
- Main menu background music.
    
- Valid and invalid selection feedback.
    
- Successful and unsuccessful operation feedback.
    
- Pagination and menu navigation sounds.
    
- Anomaly maintenance audio.
    
- Anomaly artwork presentation audio.
    
- Customized Secret Console audio.
    
- Emergency broadcast audio.
    
- System-specific background music transitions.
    

### 3.2 Expanded Anomaly Registry

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#32-expanded-anomaly-registry)

Expanded the master anomaly registry to contain 101 unique anomaly definitions.

|Discovery Category|Entries|
|---|---|
|Standard|30|
|Intelligence|50|
|Narrative|17|
|Special|4|
|**Total**|**101**|

The categorized registry establishes a foundation for multiple discovery methods and future gameplay expansion.

### 3.3 Anomaly Discovery and Acquisition

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#33-anomaly-discovery-and-acquisition)

Implemented mission-based anomaly discovery and acquisition through Field Operations.

The system supports:

- Probability-based anomaly discovery.
    
- Mission outcome eligibility.
    
- Selection from eligible anomaly discovery pools.
    
- Duplicate acquisition prevention.
    
- Outcome-dependent starting stability.
    
- Registration of acquired anomalies within the facility.
    
- Automatic presentation of newly acquired anomaly artwork.
    
- Integration with daily operational reporting.
    

This feature creates meaningful interaction between Field Operations, anomaly discovery, the master anomaly database, facility management, and interface systems.

### 3.4 Randomized Operational Events

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#34-randomized-operational-events)

Implemented ten randomized operational events that introduce additional uncertainty into facility management.

The event system includes:

- A 10% daily occurrence probability.
    
- Beneficial and detrimental consequences.
    
- Repeatable event definitions.
    
- Automatic resource and stability adjustments.
    
- Integration with daily operations.
    
- Dedicated emergency broadcasts.
    
- Context-specific audio feedback.
    

These events introduce additional strategic considerations and increase gameplay variability.

### 3.5 Emergency Broadcast Interface

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#35-emergency-broadcast-interface)

Developed a dedicated emergency broadcast interface for randomized operational events.

The interface presents event identification, narrative descriptions, operational consequences, color-coded information, and director acknowledgement requirements.

Following acknowledgement, the application restores the normal facility interface.

### 3.6 Restricted Communications

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#36-restricted-communications)

Expanded and refined the Secret Console and restricted communications interfaces.

Improvements include:

- Redesigned restricted access presentation.
    
- Customized background music and sound effects.
    
- Incoming communications and message archives.
    
- Sender-specific color identification.
    
- Transmission metadata.
    
- Read and unread message tracking.
    
- Improved message navigation.
    
- Consistent restricted terminal formatting.
    

### 3.7 C.H.A.O.S. Operations Guide

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#37-chaos-operations-guide)

Implemented a nine-page interactive operations guide accessible through the main menu.

The guide introduces players to facility management, operational systems, progression mechanics, randomized events, and recommended director procedures.

The guide uses consistent pagination, audio feedback, and in-universe terminal presentation.

### 3.8 Quality-of-Life Improvements

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#38-quality-of-life-improvements)

Improved the overall usability and consistency of the application through:

- Standardized menu navigation.
    
- Immediate SPACE-key menu exits.
    
- Consistent pagination controls.
    
- Improved anomaly registry navigation.
    
- Improved personnel roster presentation.
    
- Refined console positioning.
    
- Color-coded validation feedback.
    
- Improved daily operational reporting.
    
- Consistent menu transitions.
    

---

## 4. Development Requirements

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#4-development-requirements)

### Multiple Completed Features

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#multiple-completed-features)

The application demonstrates multiple completed and interconnected gameplay systems.

|Gameplay System|Current Implementation|
|---|---|
|Facility Management|Operational|
|Resource Management|Operational|
|Personnel Management|Six specializations|
|Anomaly Containment|Operational|
|Anomaly Registry|101 definitions|
|Facility Upgrades|Four categories, three levels each|
|Department Construction|Ten departments|
|Field Operations|Twenty missions|
|Anomaly Acquisition|Operational|
|Randomized Events|Ten events|
|Anomaly Research|Foundational functionality|
|Restricted Communications|Operational|
|Audio Integration|Operational|
|Operations Guide|Nine interactive pages|

### Interaction Between Classes and Objects

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#interaction-between-classes-and-objects)

The application demonstrates meaningful interaction between multiple classes and gameplay systems.

Examples include:

- `Game` coordinates application flow and daily operations.
    
- `Facility` manages resources, registered anomalies, personnel, and facility progression.
    
- Derived `Staff` classes contribute specialized operational behavior.
    
- `FacilityProject` and its derived classes manage construction and upgrade progression.
    
- `FieldOperations` manages mission progression and outcomes.
    
- `AnomalyDiscovery` coordinates anomaly acquisition.
    
- `AnomalyDatabase` provides master anomaly definitions.
    
- `SecretConsole` manages restricted communications and narrative presentation.
    
- Interface classes manage player interaction and presentation.
    

These systems exchange information and influence shared application state throughout gameplay.

### Meaningful Use of Vectors and Data Structures

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#meaningful-use-of-vectors-and-data-structures)

The application uses `std::vector` and supporting data structures to manage collections of gameplay objects and operational information.

Examples include:

- Registered anomalies.
    
- Personnel rosters.
    
- Active facility projects.
    
- Facility upgrade levels.
    
- Department construction status.
    
- Mission assignments.
    
- Master anomaly definitions.
    
- Restricted communications.
    
- Daily operational records.
    

The application also uses smart pointers to manage dynamically allocated polymorphic objects, including personnel and facility projects.

### Improved Code Organization

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#improved-code-organization)

The application maintains a modular, multi-file architecture with separated header and implementation files.

Object-oriented programming concepts demonstrated include:

- Encapsulation.
    
- Inheritance.
    
- Polymorphism.
    
- Abstraction.
    
- Composition.
    
- Dynamic memory management.
    

Incremental refactoring continues to improve code readability, organization, and maintainability.

### Usable and Consistent Program Flow

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#usable-and-consistent-program-flow)

The application provides a persistent main menu, consistent submenu navigation, input validation, paginated interfaces, operational feedback, and an interactive operations guide.

Players can perform facility management activities, review operational information, and advance the simulation through an interconnected gameplay loop.

---

## 5. Testing and Validation

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#5-testing-and-validation)

### Compilation and Regression Testing

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#compilation-and-regression-testing)

Development followed an incremental testing workflow:

1. Implement an individual modification.
    
2. Compile the application.
    
3. Resolve compilation or runtime issues.
    
4. Perform focused regression testing.
    
5. Verify behavior through live gameplay.
    
6. Continue development after successful validation.
    

During development, an expanded regression checkpoint produced the following results:

|Metric|Result|
|---|---|
|Automated Tests Passed|897|
|Automated Tests Failed|0|
|Scenario Simulations|196,000|

The active regression suite was subsequently streamlined to reduce development overhead while maintaining coverage of essential application behavior.

### Streamlined Regression Results

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#streamlined-regression-results)

|Metric|Result|
|---|---|
|Automated Tests Passed|88|
|Automated Tests Failed|0|
|Scenario Simulations|6,000|
|Total Executions|6,088|

**Overall Result:** ALL TESTS PASSED

### Live Gameplay Verification

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#live-gameplay-verification)

Live gameplay testing included:

- Facility resource management.
    
- Personnel hiring and assignment.
    
- Facility upgrade and department progression.
    
- Mission progression and completion.
    
- Anomaly discovery and acquisition.
    
- Randomized operational events.
    
- Emergency broadcast presentation.
    
- Restricted communications.
    
- Audio playback and transitions.
    
- Menu navigation and pagination.
    
- Operations Guide accessibility.
    

### Compilation and Execution Evidence

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#compilation-and-execution-evidence)

Screenshots documenting successful compilation, application execution, and implemented gameplay features are maintained in the repository's `images` directory.

---

## 6. Development Challenges and Learning Outcomes

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#6-development-challenges-and-learning-outcomes)

The primary challenges encountered during Milestone 3 involved integrating increasingly interconnected systems while maintaining application stability and manageable development complexity.

My level-up goal focused on improving my understanding of modular system integration and software architecture in C++.

Throughout this milestone, I strengthened my understanding of:

- Class responsibilities and dependencies.
    
- Object-oriented software architecture.
    
- Shared application state management.
    
- Centralized reusable functionality.
    
- Probability-based simulation mechanics.
    
- Dynamic object management.
    
- Audio integration.
    
- Incremental refactoring.
    
- Regression testing.
    
- Sustainable development workflows.
    

One of the most important lessons from this milestone was recognizing that effective software engineering requires managing complexity rather than simply increasing the number of features or tests.

---

## 7. Milestone 4 Development Plan

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#7-milestone-4-development-plan)

Milestone 4 will prioritize persistent data management, final application integration, and submission preparation.

### Primary Objective

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#primary-objective)

Implement persistent save and load functionality that preserves the player's facility state between application sessions.

### Planned Development

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#planned-development)

- Identify mutable application state requiring persistence.
    
- Preserve facility resources and operational progression.
    
- Preserve registered anomalies and their stability.
    
- Preserve personnel and operational assignments.
    
- Restore active facility projects and missions.
    
- Preserve research and narrative progression.
    
- Complete remaining gameplay refinements.
    
- Perform final regression testing and live gameplay verification.
    
- Update project documentation.
    
- Prepare the final application submission.
    

Additional anomaly research, technology development, intelligence operations, and narrative expansion remain opportunities for future development beyond the immediate course requirements.

---

## 8. Milestone Conclusion

[](https://github.com/jaappleman/anomaly-containment/blob/main/docs/JAppleman_Milestone_3_Development_Summary.md#8-milestone-conclusion)

Milestone 3 successfully expanded anomaly//containment beyond its initial prototype into an interconnected facility management simulation.

The application now incorporates dynamic anomaly acquisition, randomized operational events, integrated audio, restricted communications, emergency broadcasts, and consistent gameplay interfaces.

Development during this milestone emphasized functional feature expansion, incremental refactoring, meaningful interaction between classes, and improved usability.

With the major gameplay systems established, the next milestone will focus on persistent data management, final integration, and application completion.

**Milestone 3 Status:** Complete

**Next Milestone:** Persistence and Final Application Integration

---

_Order through understanding._