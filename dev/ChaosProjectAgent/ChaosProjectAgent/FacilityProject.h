#pragma once

// ============================================================
// FacilityProject.h
// Purpose: Defines the abstract base class for facility
//          projects, providing shared project information
//          and lifecycle functionality.
// ============================================================

// ======================== Includes ==========================

#include <string>

// ===================== Class Declaration ====================

class FacilityProject
{
protected:
    // ================= Project Information ==================

    std::string projectName;
    int totalDuration;
    int daysRemaining;
    bool isCompleted;

    // ================= Project Lifecycle ====================

    void advanceProjectProgress();

public:
    // ===================== Constructor ======================

    FacilityProject(std::string name, int duration);

    // ====================== Destructor ======================

    virtual ~FacilityProject() = default;

    // ================= Project Lifecycle ====================

    virtual void advanceProject() = 0;

    // ================= State Restoration =====================

    // Restore the project's saved construction progress.
    bool restoreProjectProgress(int saved_days_remaining);

    // ======================= Getters ========================

    std::string getProjectName() const;
    int getTotalDuration() const;
    int getDaysRemaining() const;
    bool getIsCompleted() const;
};