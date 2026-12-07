#pragma once

// ============================================================
// Subject.h
// Purpose: Stores anomaly artwork and visual descriptions
//          displayed throughout the facility.
// ============================================================

// ======================== Includes ==========================

#include "Helper.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

// ===================== Subject Namespace ====================

namespace Subject
{
    // ================= Anomaly Artwork Declarations ==================
    
    inline void AX000();
    inline void AX001();
    inline void AX002();
    inline void AX003();
    inline void AX004();
    inline void AX005();
    inline void AX006();
    inline void AX007();
    inline void AX008();
    inline void AX009();
    inline void AX010();
    inline void AX011();
    inline void AX012();
    inline void AX013();
    inline void AX014();
    inline void AX015();
    inline void AX016();
    inline void AX017();
    inline void AX018();
    inline void AX019();
    inline void AX020();
    inline void AX021();
    inline void AX022();
    inline void AX023();
    inline void AX024();
    inline void AX025();
    inline void AX026();
    inline void AX027();
    inline void AX028();
    inline void AX029();
    inline void AX030();
    inline void AX031();
    inline void AX032();
    inline void AX033();
    inline void AX034();
    inline void AX035();
    inline void AX036();
    inline void AX037();
    inline void AX038();
    inline void AX039();
    inline void AX040();
    inline void AX041();
    inline void AX042();
    inline void AX043();
    inline void AX044();
    inline void AX045();
    inline void AX046();
    inline void AX047();
    inline void AX048();
    inline void AX049();
    inline void AX050();
    inline void AX051();
    inline void AX052();
    inline void AX053();
    inline void AX054();
    inline void AX055();
    inline void AX056();
    inline void AX057();
    inline void AX058();
    inline void AX059();
    inline void AX050();
    inline void AX051();
    inline void AX052();
    inline void AX053();
    inline void AX054();
    inline void AX055();
    inline void AX056();
    inline void AX057();
    inline void AX058();
    inline void AX059();
    inline void AX060();
    inline void AX061();
    inline void AX062();
    inline void AX063();
    inline void AX064();
    inline void AX065();
    inline void AX066();
    inline void AX067();
    inline void AX068();
    inline void AX069();
    inline void AX070();
    inline void AX071();
    inline void AX072();
    inline void AX073();
    inline void AX074();
    inline void AX075();
    inline void AX076();
    inline void AX077();
    inline void AX078();
    inline void AX079();
    inline void AX080();
    inline void AX081();
    inline void AX082();
    inline void AX083();
    inline void AX084();
    inline void AX085();
    inline void AX086();
    inline void AX087();
    inline void AX088();
    inline void AX089();
    inline void AX090();
    inline void AX091();
    inline void AX092();
    inline void AX093();
    inline void AX094();
    inline void AX095();
    inline void AX096();
    inline void AX097();
    inline void AX098();
    inline void AX099();
    inline void AX100();

    // ================= Anomaly Artwork Selector ==================

    inline void displaySubject(const std::string& anomalyID)
    {
        // Validate the anomaly ID format.
        if (anomalyID.length() != 5 ||
            anomalyID.substr(0, 2) != "AX" ||
            !std::all_of(anomalyID.begin() + 2, anomalyID.end(),
                [](unsigned char character)
                {
                    return std::isdigit(character);
                }))
        {
            std::cout << "Invalid anomaly artwork ID.\n";
            return;
        }

        // Convert the numeric portion of the ID.
        int anomalyNumber = std::stoi(anomalyID.substr(2));

        // Route to the corresponding artwork function.
        switch (anomalyNumber)
        {
        case 0: AX000(); break;
        case 1: AX001(); break;
        case 2: AX002(); break;
        case 3: AX003(); break;
        case 4: AX004(); break;
        case 5: AX005(); break;
        case 6: AX006(); break;
        case 7: AX007(); break;
        case 8: AX008(); break;
        case 9: AX009(); break;
        case 10: AX010(); break;
        case 11: AX011(); break;
        case 12: AX012(); break;
        case 13: AX013(); break;
        case 14: AX014(); break;
        case 15: AX015(); break;
        case 16: AX016(); break;
        case 17: AX017(); break;
        case 18: AX018(); break;
        case 19: AX019(); break;
        case 20: AX020(); break;
        case 21: AX021(); break;
        case 22: AX022(); break;
        case 23: AX023(); break;
        case 24: AX024(); break;
        case 25: AX025(); break;
        case 26: AX026(); break;
        case 27: AX027(); break;
        case 28: AX028(); break;
        case 29: AX029(); break;
        case 30: AX030(); break;
        case 31: AX031(); break;
        case 32: AX032(); break;
        case 33: AX033(); break;
        case 34: AX034(); break;
        case 35: AX035(); break;
        case 36: AX036(); break;
        case 37: AX037(); break;
        case 38: AX038(); break;
        case 39: AX039(); break;
        case 40: AX040(); break;
        case 41: AX041(); break;
        case 42: AX042(); break;
        case 43: AX043(); break;
        case 44: AX044(); break;
        case 45: AX045(); break;
        case 46: AX046(); break;
        case 47: AX047(); break;
        case 48: AX048(); break;
        case 49: AX049(); break;
        case 50: AX050(); break;
        case 51: AX051(); break;
        case 52: AX052(); break;
        case 53: AX053(); break;
        case 54: AX054(); break;
        case 55: AX055(); break;
        case 56: AX056(); break;
        case 57: AX057(); break;
        case 58: AX058(); break;
        case 59: AX059(); break;
        case 60: AX060(); break;
        case 61: AX061(); break;
        case 62: AX062(); break;
        case 63: AX063(); break;
        case 64: AX064(); break;
        case 65: AX065(); break;
        case 66: AX066(); break;
        case 67: AX067(); break;
        case 68: AX068(); break;
        case 69: AX069(); break;
        case 70: AX070(); break;
        case 71: AX071(); break;
        case 72: AX072(); break;
        case 73: AX073(); break;
        case 74: AX074(); break;
        case 75: AX075(); break;
        case 76: AX076(); break;
        case 77: AX077(); break;
        case 78: AX078(); break;
        case 79: AX079(); break;
        case 80: AX080(); break;
        case 81: AX081(); break;
        case 82: AX082(); break;
        case 83: AX083(); break;
        case 84: AX084(); break;
        case 85: AX085(); break;
        case 86: AX086(); break;
        case 87: AX087(); break;
        case 88: AX088(); break;
        case 89: AX089(); break;
        case 90: AX090(); break;
        case 91: AX091(); break;
        case 92: AX092(); break;
        case 93: AX093(); break;
        case 94: AX094(); break;
        case 95: AX095(); break;
        case 96: AX096(); break;
        case 97: AX097(); break;
        case 98: AX098(); break;
        case 99: AX099(); break;
        case 100: AX100(); break;

        default:
            std::cout << "Anomaly artwork not found.\n";
            break;
        }
    }
}