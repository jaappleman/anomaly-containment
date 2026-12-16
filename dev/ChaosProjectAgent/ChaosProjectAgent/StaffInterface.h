#pragma once

// ============================================================
// StaffInterface.h
// Purpose: Defines the StaffInterface class, which manages
//          staff-related player interactions, recruitment,
//          dismissal, and roster presentation.
// ============================================================

#include <string>

// ================= Forward Declarations =====================

class Facility;

// ===================== Class Declaration ====================

class StaffInterface
{
private:
    // Reference the existing facility instance.
    Facility& facility;

public:
    // ===================== Constructor ======================

    // Initialize the staff management interface.
    explicit StaffInterface(Facility& facility);

    // ================= Staff Management =====================

    // Manage personnel registration, recruitment, and dismissal.
    void managePersonnel();

    // Display the registered facility personnel with optional
    // contextual feedback above the paginated roster.
    void displayStaffRoster(
        const std::string& status_message = ""
    );

    // Manage the recruitment of new staff members.
    void hireStaff();

    // Manage the dismissal of existing staff members.
    void dismissStaff();
};
