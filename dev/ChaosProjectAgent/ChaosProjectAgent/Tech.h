#pragma once

// ============================================================
// Subject.h
// Purpose: Stores anomaly artwork and visual descriptions
//          displayed throughout the facility.
// ============================================================

// ======================== Includes ==========================

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

#include "Helper.h"
#include "SubjectA.h"
#include "SubjectB.h"
#include "SubjectC.h"
#include "SubjectD.h"
#include "SubjectE.h"

// ===================== Subject Namespace ====================

namespace Tech
{
    // ================= Anomaly Tech Selector ==================


    inline void displaySubject(const std::string& techID)
    {
        // Validate the anomaly ID format.
        if (techID.length() != 5 ||
            techID.substr(0, 2) != "AT" ||
            !std::all_of(techID.begin() + 2, techID.end(),
                [](unsigned char character)
                {
                    return std::isdigit(character);
                }))
        {
            std::cout << "Invalid anomaly artwork ID.\n";
            return;
        }

        // Convert the numeric portion of the ID.
        int techNumber = std::stoi(techID.substr(2));

        // Route to the corresponding artwork function.
        switch(techNumber)
        {

        case 1: AT001(); break;
        case 2: AT002(); break;
        case 3: AT003(); break;
        case 4: AT004(); break;
        case 5: AT005(); break;
        case 6: AT006(); break;
        case 7: AT007(); break;
        case 8: AT008(); break;
        case 9: AT009(); break;
        case 10: AT010(); break;
        case 11: AT011(); break;
        case 12: AT012(); break;
        case 13: AT013(); break;
        case 14: AT014(); break;
        case 15: AT015(); break;
        case 16: AT016(); break;
        case 17: AT017(); break;
        case 18: AT018(); break;
        case 19: AT019(); break;
        case 20: AT020(); break;

        default:
            std::cout << "Anomaly tech not found.\n";
            break;
        }
    }
    
}
