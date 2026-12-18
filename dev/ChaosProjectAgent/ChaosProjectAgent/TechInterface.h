#pragma once

#include <functional>

// ============================================================
// TechInterface.h
// Purpose: Defines the TechInterface class, which manages
//          technology-related player interactions, development
//          assignments, unlocked benefits, and artwork viewing.
// ============================================================

// ================= Forward Declarations ====================

class Facility;

// ===================== Class Declaration ====================

class TechInterface
{
private:
    // Reference the existing facility instance.
    Facility& facility;

    // ================= Technology Management ================

    // Display all registered technologies.
    void displayTechnologyRegistry();

    // Initiate technology development and assign Engineers.
    void initiateTechnologyDevelopment();

    // Display active technology development projects.
    void displayActiveDevelopmentProjects();

    // Display unlocked technologies and their benefits.
    void displayUnlockedTechnologies();

    void displayTechnologyArtwork(
        const std::function<void()>& restoreMainMenu);

public:
    // ===================== Constructor ======================

    // Initialize the technology management interface.
    explicit TechInterface(Facility& facility);

    // ================= Player Interface =====================

    // Manage technology-related player interactions.
    void manageTechnologies(
        const std::function<void()>& restoreMainMenu);
};