# 🚀  Project & Portfolio 1

### Joshua Appleman

Hello my name is [Joshua Appleman]. I am a student from [Akron, Ohio]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

# anomaly//containment

## Milestone 3: Expanding Your Program

**Development Period:** Week 3  
**Development Focus:** Feature Expansion, Refactoring, System Integration, and Usability

---
# ## Feedback Integration and Development Decisions

Peer and instructor feedback contributed to several architectural decisions, gameplay improvements, and future development priorities during Milestone 3.

### Ian Campbell: Event Architecture and Data Persistence

**Feedback Received:**

- Consider a dedicated event management class to reduce dependencies between gameplay systems.
    
- Evaluate potential progress loss when relying exclusively on save-on-exit functionality.
    
- Explore delayed consequences based on previous player decisions.
    

**Development Response:**

The randomized event system was designed around modular event processing, existing facility resource management functionality, and separate emergency broadcast presentation.

This approach supports future expansion without requiring extensive modifications to unrelated gameplay systems.

The concern regarding unexpected application termination also influenced the planned persistence strategy for Milestone 4. Rather than relying exclusively on saving when the application exits, automatic saving at appropriate operational checkpoints will be evaluated.

**Status:** Event architecture principles incorporated; persistence improvements planned.

### Andrew Machnik: Audio Transitions and Player Controls

**Feedback Received:**

- Consider how background music and sound effects transition during unexpected gameplay events.
    
- Consider independent volume controls for music and sound effects.
    

**Development Response:**

Implemented a dedicated emergency broadcast sequence that temporarily interrupts normal gameplay presentation, plays contextual emergency audio, and restores the normal background music following director acknowledgement.

The existing independent music and sound effect playback architecture provides a foundation for future audio configuration options.

**Status:** Emergency audio transitions implemented; independent player-configurable volume controls deferred.

### Jacob DeLong: Reactive Gameplay Events

**Feedback Received:**

- Develop events influenced by existing gameplay conditions.
    
- Consider anomaly-dependent event triggers.
    
- Establish support for both randomized and planned events.
    

**Development Response:**

Implemented ten randomized operational events that interact with existing facility resources, research progression, facility stability, and anomaly stability.

The initial implementation prioritizes reliable event processing and integration with daily operations before introducing more complex conditional triggers.

Future expansion may include events influenced by:

- Registered anomaly identities.
    
- Anomaly containment conditions.
    
- Facility resource thresholds.
    
- Completed research.
    
- Department construction.
    
- Previous mission outcomes.
    
- Historical player decisions.
    

These additions could create a more reactive simulation in which operational decisions influence future gameplay conditions.

**Status:** Foundational randomized event functionality implemented; conditional and planned event triggers deferred.

### Kari Asphodel: Version Control and GitHub Workflow

**Feedback Received:**

- Continue maintaining descriptive commits and proper branch management.
    
- Recognize that merge conflicts result from competing changes to the same section of code.
    
- Understand that Pull Requests propose changes for review before merging.
    

**Development Response:**

Instructor feedback reinforced the importance of understanding version control operations rather than simply completing the required GitHub workflow.

The previous merge conflict was successfully resolved while preserving both original messages. Moving forward, incremental commits, branch management, Pull Request review, and deliberate conflict resolution will remain important components of the development process.

**Status:** Feedback incorporated into version control understanding and ongoing development practices.

### Reflection on Feedback Integration

The feedback received during Milestone 3 reinforced the importance of modular architecture, reliable data persistence, immersive interface design, reactive gameplay systems, and responsible version control practices.

Rather than immediately implementing every suggestion, I evaluated each recommendation according to its relevance, implementation complexity, and alignment with the remaining development schedule.

This allowed me to incorporate applicable improvements while identifying additional opportunities for future development without compromising the primary objectives of the current milestone.