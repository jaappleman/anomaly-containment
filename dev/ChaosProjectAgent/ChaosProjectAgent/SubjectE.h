#pragma once

// ============================================================
// SubjectC.h
// Purpose: Stores anomaly artwork and visual descriptions
//          displayed throughout the facility.
// ============================================================

// ======================== Includes ==========================

#include <iostream>
#include <string>

#include "Helper.h"

// ===================== Subject Namespace ====================

namespace Subject
{
    // ================= Anomaly Registry =======================

    // ID and Designation format [AX - XXX] The [NAME OF ANOMALY]

    inline void AX081()
    {
        std::cout << R"(

)";
    }

    inline void AX082()
    {
        std::cout << R"(

)";
    }

    inline void AX083()
    {
        std::cout << R"(

)";
    }

    inline void AX084()
    {
        std::cout << R"(

)";
    }

    inline void AX085()
    {
        std::cout << R"(

)";
    }

    inline void AX086()
    {
        std::cout << R"(

)";
    }

    inline void AX087()
    {
        std::cout << R"(

)";
    }

    inline void AX088()
    {
        std::cout << R"(

)";
    }

    inline void AX089()
    {
        std::cout << R"(

)";
    }

    inline void AX090()
    {
        std::cout << R"(

)";
    }

    inline void AX091()
    {
        std::cout << R"(

)";
    }

    inline void AX092()
    {
        std::cout << R"(

)";
    }

    inline void AX093()
    {
        std::cout << R"(

)";
    }

    inline void AX094()
    {
        std::cout << R"(

)";
    }

    inline void AX095()
    {
        std::cout << R"(
 
)";
    }

    inline void AX096()
    {
        std::cout << R"(

)";
    }

    inline void AX097()
    {
        std::cout << R"(

)";
    }

    inline void AX098()
    {
        std::cout << R"(

)";
    }

    inline void AX099()
    {
        std::cout << R"(

)";
    }

    inline void AX100()
    {
        std::cout << R"(

)";
    }

    // ================= Anomaly Artwork Selector ==================

    inline void displaySubject(const std::string& anomalyID)
    {
        if (anomalyID == "AX081") AX081();
        else if (anomalyID == "AX082") AX082();
        else if (anomalyID == "AX083") AX083();
        else if (anomalyID == "AX084") AX084();
        else if (anomalyID == "AX085") AX085();
        else if (anomalyID == "AX086") AX086();
        else if (anomalyID == "AX087") AX087();
        else if (anomalyID == "AX088") AX088();
        else if (anomalyID == "AX089") AX089();
        else if (anomalyID == "AX090") AX090();
        else if (anomalyID == "AX091") AX091();
        else if (anomalyID == "AX092") AX092();
        else if (anomalyID == "AX093") AX093();
        else if (anomalyID == "AX094") AX094();
        else if (anomalyID == "AX095") AX095();
        else if (anomalyID == "AX096") AX096();
        else if (anomalyID == "AX097") AX097();
        else if (anomalyID == "AX098") AX098();
        else if (anomalyID == "AX099") AX099();
        else if (anomalyID == "AX100") AX100();
    }

}