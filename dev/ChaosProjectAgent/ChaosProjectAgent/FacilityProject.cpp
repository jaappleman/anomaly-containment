
#include "FacilityProject.h"

// ============================================================
// FacilityProject.cpp
// Purpose: Implements shared facility project functionality,
//          including project initialization, daily progression,
//          completion tracking, and information retrieval.
// ============================================================

// ===================== Constructor ==========================

// Initialize a facility project.
FacilityProject::FacilityProject(std::string name, int duration)
    : projectName(name),
    totalDuration(duration),
    daysRemaining(duration),
    isCompleted(false)
{
}

// ================= Project Lifecycle ========================

// Advance the project by one in-game day.
void FacilityProject::advanceProjectProgress()
{
    if (isCompleted)
    {
        return;
    }

    if (daysRemaining > 0)
    {
        daysRemaining--;
    }

    if (daysRemaining <= 0)
    {
        isCompleted = true;
    }
}

// ================= State Restoration =====================

// Restore the project's saved construction progress.
bool FacilityProject::restoreProjectProgress(
    int saved_days_remaining
)
{
    // Validate the original project duration and saved progress.
    if (totalDuration <= 0 ||
        saved_days_remaining < 0 ||
        saved_days_remaining > totalDuration)
    {
        return false;
    }

    // Restore the remaining construction duration.
    daysRemaining = saved_days_remaining;

    // Derive completion status from the remaining duration.
    isCompleted = (daysRemaining == 0);

    return true;
}

// ======================= Getters ============================

// Return the project name.
std::string FacilityProject::getProjectName() const
{
    return projectName;
}

// Return the original project duration.
int FacilityProject::getTotalDuration() const
{
    return totalDuration;
}

// Return the number of days remaining.
int FacilityProject::getDaysRemaining() const
{
    return daysRemaining;
}

// Return whether the project has been completed.
bool FacilityProject::getIsCompleted() const
{
    return isCompleted;
}
