#pragma once

// ============================================================
// GameplayGuide.h
// Purpose: Defines the GameplayGuide class, which introduces
//          players to facility operations and provides access
//          to the C.H.A.O.S. Operations Guide.
// ============================================================

// ===================== Class Declaration ====================

class GameplayGuide
{
private:
    // ================= Guide Configuration ==================

    // Total number of available gameplay guide pages.
    static constexpr int TOTAL_PAGES = 12;

    // Right-hand panel starting column.
    static constexpr short PANEL_START = 60;

    // Right-hand panel starting row.
    static constexpr short PANEL_TOP = 0;

    // ==================== Page Rendering ====================

    void displayPage(
        int page,
        bool invalidSelection
    ) const;

    // ==================== Page Content ======================

    void displayIntroduction(short& displayRow) const;
    void displayFoundationDoctrines(short& displayRow) const;
    void displayInstitutionalAuthority(short& displayRow) const;
    void displayAnomalyContainment(short& displayRow) const;
    void displayFacilityResources(short& displayRow) const;
    void displayPersonnelManagement(short& displayRow) const;
    void displayFacilityDevelopment(short& displayRow) const;
    void displayAnomalyResearch(short& displayRow) const;
    void displayFieldOperations(short& displayRow) const;
    void displayDailyOperations(short& displayRow) const;
    void displayArchivalContinuity(short& displayRow) const;
    void displayDirectorProcedures(short& displayRow) const;

    // ==================== Guide Navigation ==================

    void displayNavigation(
        int currentPage,
        short& displayRow,
        bool invalidSelection
    ) const;

public:
    // ==================== Guide Interface ===================

    // Display the interactive C.H.A.O.S. Operations Guide.
    void display() const;
};