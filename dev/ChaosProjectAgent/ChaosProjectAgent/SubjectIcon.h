#pragma once
// ============================================================
// SubjectIcon.h
// Purpose: Stores anomaly artwork icons for the dossier files.
// ============================================================

// ======================== Includes ==========================

#include <iostream>
#include <string>
#include "Helper.h"
#include "SubjectIconA.h"
#include "SubjectIconB.h"
#include "SubjectIconC.h"
#include "SubjectIconD.h"
#include "SubjectIconE.h"

// ===================== Subject Namespace ====================

namespace Subject
{
    // ================= Anomaly Icon Selector ==================

    inline void displayIcon(const std::string& anomalyID)
    {
        if (anomalyID == "AX001") AXi001();
        else if (anomalyID == "AX002") AXi002();
        else if (anomalyID == "AX003") AXi003();
        else if (anomalyID == "AX004") AXi004();
        else if (anomalyID == "AX005") AXi005();
        else if (anomalyID == "AX006") AXi006();
        else if (anomalyID == "AX007") AXi007();
        else if (anomalyID == "AX008") AXi008();
        else if (anomalyID == "AX009") AXi009();
        else if (anomalyID == "AX010") AXi010();
        else if (anomalyID == "AX011") AXi011();
        else if (anomalyID == "AX012") AXi012();
        else if (anomalyID == "AX013") AXi013();
        else if (anomalyID == "AX014") AXi014();
        else if (anomalyID == "AX015") AXi015();
        else if (anomalyID == "AX016") AXi016();
        else if (anomalyID == "AX017") AXi017();
        else if (anomalyID == "AX018") AXi018();
        else if (anomalyID == "AX019") AXi019();
        else if (anomalyID == "AX020") AXi020();
        else AXi000();
    }

}
