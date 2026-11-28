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

    inline void AX061()
    {
        std::cout << R"(

)";
    }

    inline void AX062()
    {
        std::cout << R"(

)";
    }

    inline void AX063()
    {
        std::cout << R"(

)";
    }

    inline void AX064()
    {
        std::cout << R"(

)";
    }

    inline void AX065()
    {
        std::cout << R"(

)";
    }

    inline void AX066()
    {
        std::cout << R"(

)";
    }

    inline void AX067()
    {
        std::cout << R"(

)";
    }

    inline void AX068()
    {
        std::cout << R"(

)";
    }

    inline void AX069()
    {
        std::cout << R"(

)";
    }

    inline void AX070()
    {
        std::cout << R"(

)";
    }

    inline void AX071()
    {
        std::cout << R"(

)";
    }

    inline void AX072()
    {
        std::cout << R"(

)";
    }

    inline void AX073()
    {
        std::cout << R"(

)";
    }

    inline void AX074()
    {
        std::cout << R"(

)";
    }

    inline void AX075()
    {
        std::cout << R"(
 
)";
    }

    inline void AX076()
    {
        std::cout << R"(

)";
    }

    inline void AX077()
    {
        std::cout << R"(

)";
    }

    inline void AX078()
    {
        std::cout << R"(

)";
    }

    inline void AX079()
    {
        std::cout << R"(

)";
    }

    inline void AX080()
    {
        std::cout << R"(

)";
    }

    // ================= Anomaly Artwork Selector ==================

    inline void displaySubject(const std::string& anomalyID)
    {
        if (anomalyID == "AX061") AX061();
        else if (anomalyID == "AX062") AX062();
        else if (anomalyID == "AX063") AX063();
        else if (anomalyID == "AX064") AX064();
        else if (anomalyID == "AX065") AX065();
        else if (anomalyID == "AX066") AX066();
        else if (anomalyID == "AX067") AX067();
        else if (anomalyID == "AX068") AX068();
        else if (anomalyID == "AX069") AX069();
        else if (anomalyID == "AX070") AX070();
        else if (anomalyID == "AX071") AX071();
        else if (anomalyID == "AX072") AX072();
        else if (anomalyID == "AX073") AX073();
        else if (anomalyID == "AX074") AX074();
        else if (anomalyID == "AX075") AX075();
        else if (anomalyID == "AX076") AX076();
        else if (anomalyID == "AX077") AX077();
        else if (anomalyID == "AX078") AX078();
        else if (anomalyID == "AX079") AX079();
        else if (anomalyID == "AX080") AX080();
    }

}