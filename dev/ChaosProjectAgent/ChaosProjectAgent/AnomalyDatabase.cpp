#include "AnomalyDatabase.h"
#include <unordered_set>
#include <stdexcept>

// Check whether an anomaly exists in the master catalog.
bool AnomalyDatabase::containsAnomaly(int anomaly_id) const
{
    // Retrieve the anomaly from the catalog.
    return getAnomalyById(anomaly_id) != nullptr;
}

// Retrieve an anomaly from the master catalog by ID.
const Anomaly* AnomalyDatabase::getAnomalyById(int anomaly_id) const
{
    // Search the catalog for a matching anomaly ID.
    for (const Anomaly& anomaly : anomalyCatalog)
    {
        if (anomaly.getAnomalyId() == anomaly_id)
        {
            return &anomaly;
        }
    }

    // Anomaly was not found.
    return nullptr;
}

// Return the number of anomalies in the master catalog.
int AnomalyDatabase::getCatalogSize() const
{
    return static_cast<int>(anomalyCatalog.size());
}

// Retrieve the complete master anomaly catalog.
const std::vector<Anomaly>& AnomalyDatabase::getCatalog() const
{
    return anomalyCatalog;
}

// Initialize the master anomaly catalog.
void AnomalyDatabase::initializeCatalog()
{
    // Prevent repeated initialization from invalidating
    // existing anomaly pointers.
    if (catalogInitialized)
    {
        return;
    }

    // Reserve storage for the complete planned master catalog.
    anomalyCatalog.reserve(101);

    // ========================================================
    //                      AX000
    // ========================================================

    anomalyCatalog.emplace_back(
        0,
        "Appleman",
        "A bearded man in a plaid shirt appears in server rooms wearing a disconnected headset, smiling with his hands arranged in a heart shape. Every active display reproduces his face. He claims the facility is a simulation developed for a class. No corresponding development records exist. His familiarity with the Director remains unexplained. Alternate designations include The Developer, The Simulation Engineer, The Friendly Face, The Alpha Anomaly and Subject Zero.",
        100
    );

    // ========================================================
    //                      AX001
    // ========================================================

    anomalyCatalog.emplace_back(
        1,
        "The Whisper Archive",
        "Records Room 4 contains documents predating their own creation. Continuous whispering originates from the shelves, and prolonged exposure grants personnel knowledge beyond their clearance, including details of future events. Books left open overnight appear to examine their next reader. Several records have been amended to include the reader's reaction to opening them.",
        100
    );

    // ========================================================
    //                      AX002
    // ========================================================

    anomalyCatalog.emplace_back(
        2,
        "The Forgotten Signal",
        "A transmission originating from a tower demolished in 1971 was first detected in 1974. Disconnected receivers remain susceptible. Following a third exposure, listeners report hearing their names called from a considerable distance. Subsequent reports describe progressively shorter distances. The transmission itself has not increased in volume.",
        100
    );

    // ========================================================
    //                      AX003
    // ========================================================

    anomalyCatalog.emplace_back(
        3,
        "The Still Tenant",
        "A motionless figure occupies the corner of any room in which it manifests, including rooms without conventional corners. Direct observation prevents detectable movement. Surveillance recordings indicate changes in position between observations. In several recordings, the entity is already facing the location from which it will next be observed.",
        100
    );

    // ========================================================
    //                      AX004
    // ========================================================

    anomalyCatalog.emplace_back(
        4,
        "The Shifting Corridor",
        "Corridor 7-East exhibits continuous spatial reconfiguration. Doors exchange positions, room numbers duplicate, and measurements cannot be reconciled. Recent surveys indicate a progressive reduction in internal width despite unchanged exterior dimensions. The corridor appears to be reorganizing itself around its occupants.",
        100
    );

    // ========================================================
    //                      AX005
    // ========================================================

    anomalyCatalog.emplace_back(
        5,
        "The Unwound",
        "A humanoid configuration of black wire continuously unravels from its lower extremities. Detached strands have appeared inside sealed cables, walls and personnel clothing. The entity's overall mass does not decrease. Engineering has suspended attempts to distinguish its original strands from the facility's existing wiring.",
        100
    );

    // ========================================================
    //                      AX006
    // ========================================================

    anomalyCatalog.emplace_back(
        6,
        "The Folded Passenger",
        "An entity occupies Elevator 2, which arrives with statistically impossible frequency. Its folded anatomy fills the car, yet passengers remain able to enter. It observes occupants without speaking or approaching them. Recent journeys include an unregistered stop between B3 and B4. The entity appears to recognize that floor.",
        100
    );

    // ========================================================
    //                      AX007
    // ========================================================

    anomalyCatalog.emplace_back(
        7,
        "The New Hire",
        "A small masked figure attended personnel orientation carrying a clipboard and valid credentials without a corresponding application. Employees shadowed for more than seven days begin forgetting their names. These names subsequently appear on its clipboard. Human Resources has been unable to determine whether the clipboard is a roster or a record of vacancies.",
        100
    );

    // ========================================================
    //                      AX008
    // ========================================================

    anomalyCatalog.emplace_back(
        8,
        "Asphodel",
        "A woman inhabits the facility's oldest terminal and conducts readings using a unique deck of 78 ASCII cards. Every recorded prediction has materialized within 72 hours, without favorable outcomes. No audible speech has been documented. The final card remains face-down. Personnel who have seen it cannot explain its contents, although all insist the reading was complete.",
        100
    );

    // ========================================================
    //                      AX009
    // ========================================================

    anomalyCatalog.emplace_back(
        9,
        "The Orphaned Vigilante",
        "A costumed entity recovered from a maintenance shaft regards the facility as its city and personnel as suspected criminals. It conducts nightly patrols and produces handwritten confessions for offenses that appear imaginary. Subsequent investigations consistently identify a factual element in each confession. Its understanding of events appears more reliable than its understanding of identity.",
        100
    );

    // ========================================================
    //                      AX010
    // ========================================================

    anomalyCatalog.emplace_back(
        10,
        "The Kneeling Ones",
        "Seven employees entered Storage Room 12 at 03:14 and knelt facing a wall. They remain responsive to neither instruction nor environmental change, despite normal vital signs. An immense hand-shaped impression has developed on the opposite surface. The cracks continue to extend, and one additional employee joins the group each day.",
        100
    );

    // ========================================================
    //                      AX011
    // ========================================================

    anomalyCatalog.emplace_back(
        11,
        "The Grasping Shroud",
        "An entity occupies the space above the old administrative ceiling. Each interruption in lighting corresponds to a lower position. Objects and personnel retained by the entity have not returned. The office remains furnished for its former occupants. Their desks are occasionally found rearranged.",
        100
    );

    // ========================================================
    //                      AX012
    // ========================================================

    anomalyCatalog.emplace_back(
        12,
        "The Screaming Hive",
        "A swarm of black flies maintains the configuration of an open-mouthed human face. No sound is detectable until an observer deliberately listens. Recordings contain recognizable voices, but researchers disagree on whose voice is present. Each insists the others would recognize it if they listened properly.",
        100
    );

    // ========================================================
    //                      AX013
    // ========================================================

    anomalyCatalog.emplace_back(
        13,
        "The Faceless Watcher",
        "An immense eye suspended by rootlike structures has displaced the security office ceiling. Facility monitors display its image regardless of camera selection. Recorded observations increasingly precede the events they depict. Security personnel have begun receiving footage of themselves reviewing footage that has not yet been recorded.",
        100
    );

    // ========================================================
    //                      AX014
    // ========================================================

    anomalyCatalog.emplace_back(
        14,
        "The Hungry Shadow",
        "An uncast shadow occupies the wall of Corridor 5. Its movements are independent of surrounding illumination. Extended fingers initially passed through nearby objects without resistance, but their material density increases nightly. The shadow has recently begun appearing in photographs taken with the corridor lights off.",
        100
    );

    // ========================================================
    //                      AX015
    // ========================================================

    anomalyCatalog.emplace_back(
        15,
        "The Void Well",
        "A circular shaft in Sealed Room 8 has no measurable depth. Darkness and indistinct voices periodically emerge from its opening. Four chains restrict access following the initial expedition. Inspection confirms that their mounting hardware was installed from inside the sealed room. No installation team is listed in the expedition records.",
        100
    );

    // ========================================================
    //                      AX016
    // ========================================================

    anomalyCatalog.emplace_back(
        16,
        "The Unit & Its Supervisor",
        "A robotic vacuum transports a black cat through the facility while distributing debris into deliberate patterns. The cat appears to direct its movements. Researchers have identified recurring architectural features in the resulting maps. Several routes terminate in areas absent from current facility plans.",
        100
    );

    // ========================================================
    //                      AX017
    // ========================================================

    anomalyCatalog.emplace_back(
        17,
        "Hinders",
        "A former programming instructor carrying a whiteboard marker manifests near poorly understood code. The entity traverses affected surfaces with unusual speed and responds adversely to indiscriminate experimentation. Providing a whiteboard initiates an extended explanation. Personnel are advised to take notes. The entity appears capable of distinguishing comprehension from agreement.",
        100
    );

    // ========================================================
    //                      AX018
    // ========================================================

    anomalyCatalog.emplace_back(
        18,
        "The Spliced Drifter",
        "A floating humanoid configuration consists of disconnected, spatially misaligned sections. Contact produces disturbances in the sequence of memory and movement without observable physical injury. The entity appears to search for a component missing since a teleportation experiment. Some affected personnel remember the search ending. No two accounts agree on when.",
        100
    );

    // ========================================================
    //                      AX019
    // ========================================================

    anomalyCatalog.emplace_back(
        19,
        "The Memory Thief",
        "An entity approaches sleeping personnel and withdraws a thin white filament associated with autobiographical memory. Affected individuals initially report restful sleep, followed by progressive loss of personal information. Researchers suspect the entity is assembling an identity of its own. Its developing features appear increasingly familiar to the affected personnel.",
        100
    );

    // ========================================================
    //                      AX020
    // ========================================================

    anomalyCatalog.emplace_back(
        20,
        "The Submerged",
        "Sonar surveys of the Sublevel 3 reservoir indicate depths incompatible with its twelve-foot construction. A massive presence remains below the measurable surface and rises slightly in response to illumination. Water levels increase by half an inch each week without detectable inflow. The reservoir's original depth markers remain unchanged.",
        100
    );

    // ========================================================
    //                      AX021
    // ========================================================

    anomalyCatalog.emplace_back(
        21,
        "The Spider's Web",
        "A web in Store Room R-2 forms the outline of a standing person. Each strand incorporates a hair belonging to a current employee. Severed strands correspond to persistent interruptions in their owners' thoughts. The resident spider now severs one strand daily, proceeding toward the center of the outline. No replacement strands have been observed.",
        100
    );

    // ========================================================
    //                      AX022
    // ========================================================

    anomalyCatalog.emplace_back(
        22,
        "The Surprise Box",
        "A wooden jack-in-the-box plays its melody at night without movement of its crank. Its lid remains slightly open, with an unidentified hand visible beneath it. Each successive performance extends several notes beyond the previous one. Researchers have been unable to identify the melody or establish how many notes remain.",
        100
    );

    // ========================================================
    //                      AX023
    // ========================================================

    anomalyCatalog.emplace_back(
        23,
        "The Imaginary",
        "A girl stands facing a corner and counts aloud toward ten. During each count, an unidentified tall figure manifests in the nearest doorway. No anomalous hostility has been attributed to the girl herself. Containment requires interruption before the final number. The interval available to personnel is decreasing.",
        100
    );

    // ========================================================
    //                      AX024
    // ========================================================

    anomalyCatalog.emplace_back(
        24,
        "The Familiar Face",
        "A cracked porcelain mask causes observers to recognize its wearer as a deceased loved one. Wearers become increasingly reluctant to remove it, and removal becomes impossible after nine days. The fracture in the mask corresponds to a mark first observed on its most recent wearer. The mask's original appearance is undocumented.",
        100
    );

    // ========================================================
    //                      AX025
    // ========================================================

    anomalyCatalog.emplace_back(
        25,
        "The Late Reflection",
        "An antique floor mirror depicts a woman facing away from the observer despite the absence of a corresponding subject. Each night she advances farther into the reflected room. The reflected architecture appears to have a finite depth. Personnel monitoring the mirror have begun calculating when she will reach its rear wall.",
        100
    );

    // ========================================================
    //                      AX026
    // ========================================================

    anomalyCatalog.emplace_back(
        26,
        "The Keymonger",
        "A crow composed of iron keys carries an additional key in its beak. Every identified component has operated a facility lock. Missing keys are followed by the growth of new feathers. Its latest key corresponds to the main containment vault. The entity has repeatedly visited the vault without attempting entry.",
        100
    );

    // ========================================================
    //                      AX027
    // ========================================================

    anomalyCatalog.emplace_back(
        27,
        "The Headcount",
        "A figure in a sealed hazmat suit conducts headcounts at shift changes. Its recorded total consistently exceeds the personnel roster by one. The additional identity remains undisclosed. On one occasion the totals matched exactly. Personnel present during that shift subsequently reported persistent sleeplessness. The figure has resumed its usual count.",
        100
    );

    // ========================================================
    //                      AX028
    // ========================================================

    anomalyCatalog.emplace_back(
        28,
        "The Turndown",
        "Bed 31 retains a warm, human-shaped depression beneath its blanket despite being visibly unoccupied. Housekeeping restores the bed each morning; the depression returns by noon. Its last occupant reported that someone shifted aside to accommodate him. He departed the facility in 2023 but never arrived home. The slippers beside the bed remain his size.",
        100
    );

    // ========================================================
    //                      AX029
    // ========================================================

    anomalyCatalog.emplace_back(
        29,
        "The Neighbor",
        "An elongated observer appears above partitions in open-plan offices. It neither speaks nor approaches personnel. Witnesses consistently report discovering it already watching them. Its preferred cubicle is always the one designated for the next employee, including assignments not yet communicated by Human Resources.",
        100
    );

    // ========================================================
    //                      AX030
    // ========================================================

    anomalyCatalog.emplace_back(
        30,
        "The Pale Colossus",
        "A pale colossal figure towers above a nearby town. Its apparent height remains constant when viewed from different distances, preventing reliable measurement. Residents disagree on when it first appeared. Archived photographs suggest it has occupied the skyline for decades, although no contemporary record acknowledges its presence.",
        100
    );

    // ========================================================
    //                      AX031
    // ========================================================

    anomalyCatalog.emplace_back(
        31,
        "The Comfort Object",
        "A worn teddy bear with a missing eye and a sealed abdominal zipper induces unusually restful, dreamless sleep. Following each use, inspection reveals an additional row of toothlike structures behind the zipper. Handling has been suspended. Requests for authorized use continue to increase, including from personnel who have never handled it.",
        100
    );

    // ========================================================
    //                      AX032
    // ========================================================

    anomalyCatalog.emplace_back(
        32,
        "The Donated Organ",
        "An unidentified heart in Specimen Jar SJ-0 synchronizes with the newest employee's pulse. On 2024-08-11 its rhythm ceased for forty seconds before resuming at an unfamiliar rate. All registered personnel were accounted for, and no hiring occurred that morning. The specimen continues to follow the unregistered rhythm.",
        100
    );

    // ========================================================
    //                      AX033
    // ========================================================

    anomalyCatalog.emplace_back(
        33,
        "The Welcome Mat",
        "A handleless door terminates the Sublevel 6 corridor. No opening has been recorded. Neatly arranged shoes accumulate outside it in correspondence with personnel disappearances. The latest pair is child-sized. No child has been registered at the facility, and no corresponding disappearance has been reported.",
        100
    );

    // ========================================================
    //                      AX034
    // ========================================================

    anomalyCatalog.emplace_back(
        34,
        "The Aviary",
        "An ornate birdcage contains a researcher who has remained on its perch for six years despite an open door. Personnel records indicate uninterrupted active service, including correspondence and attendance at their usual desk. Both records remain current. Requests to reconcile the discrepancy have been repeatedly deferred.",
        100
    );

    // ========================================================
    //                      AX035
    // ========================================================

    anomalyCatalog.emplace_back(
        35,
        "The Intake Vent",
        "A ventilation grate on Sublevel 4 reveals a pair of eyes when corridor lighting is extinguished. Its duct was filled with concrete in 2011. For fourteen years every grate on the level expelled warm air at six-second intervals without inhalation. On 2026-10-30 the entire sublevel inhaled simultaneously.",
        100
    );

    // ========================================================
    //                      AX036
    // ========================================================

    anomalyCatalog.emplace_back(
        36,
        "The Scale Model",
        "A dollhouse in Archive Room R-7 reproduces the facility, including classified floors. Its illuminated room contains a doll corresponding to the employee currently alone there. A faceless figure advances toward that doll daily. The model has recently acquired an additional illuminated floor. No corresponding floor appears in the facility's architectural records.",
        100
    );

    // ========================================================
    //                      AX037
    // ========================================================

    anomalyCatalog.emplace_back(
        37,
        "The Door Ajar",
        "A door in the north wall of Corridor C-12 remains open exactly four centimeters. The space beyond cannot be observed. Increasing numbers of elongated fingers occupy its edge. Personnel report gradual pressure toward a wider opening. The door appears to pause whenever someone approaches, as though awaiting permission.",
        100
    );

    // ========================================================
    //                      AX038
    // ========================================================

    anomalyCatalog.emplace_back(
        38,
        "The Temper Tape",
        "A tape measure quantifies an individual's remaining patience in centimeters. Administrative personnel routinely consult it before difficult meetings. Measurements average 140 centimeters on Monday and twelve by Friday. When directed toward Containment Cell 9, it extended four hundred meters before forming a question mark. The occupant has not moved.",
        100
    );

    // ========================================================
    //                      AX039
    // ========================================================

    anomalyCatalog.emplace_back(
        39,
        "Moore",
        "A broad, bearded man identifies himself as the building services supervisor, despite having no documented appointment or office. Discovery of unpermitted construction produces a vocalization audible throughout every sublevel, including sealed compartments. Anomalous occupants become unusually quiet afterward. Permit compliance has improved. Moore remains aware of outstanding violations.",
        100
    );

    // ========================================================
    //                      AX040
    // ========================================================

    anomalyCatalog.emplace_back(
        40,
        "The Handler",
        "A wooden marionette hangs in Lost Property Room L-2 by strings extending through multiple floors. Its movements correspond to involuntary gestures performed by personnel elsewhere in the facility. Following 1,204 documented correlations, the marionette detached from its strings. Staff reported an immediate sensation of relief. The suspended strings continue to move independently.",
        100
    );

    // ========================================================
    //                      AX041
    // ========================================================

    anomalyCatalog.emplace_back(
        41,
        "The Water Cooler",
        "A water cooler on Sublevel 1 communicates accurate office gossip through formations of bubbles. Human Resources recognizes it as a confidential informant. On 2026-10-31 it announced that they were in the walls, then qualified the statement as a joke. It has not repeated that qualification. The water jug has remained unchanged since 2021.",
        100
    );

    // ========================================================
    //                      AX042
    // ========================================================

    anomalyCatalog.emplace_back(
        42,
        "The Second Moon",
        "A three-meter cratered moon floats within Storage Room S-11, influencing local water levels and exerting a measurable attraction on personnel. Its skull-like surface formation remains oriented toward the sleeping quarters. Each complete cycle raises the object by one centimeter. The remaining clearance beneath the ceiling is decreasing.",
        100
    );

    // ========================================================
    //                      AX043
    // ========================================================

    anomalyCatalog.emplace_back(
        43,
        "The Vestibule",
        "A thirty-one-meter monolith occupies a nine-meter atrium without contacting its ceiling. A wooden door at its base opens onto a corridor inaccessible to cameras. All fourteen survey personnel returned and described the interior as familiar and kind. Their families report subtle behavioral discrepancies. All fourteen have requested permission to return.",
        100
    );

    // ========================================================
    //                      AX044
    // ========================================================

    anomalyCatalog.emplace_back(
        44,
        "The Innermost",
        "A set of nesting dolls appeared on the desk of a missing researcher. Each opening produces an additional smaller figure bearing the researcher's increasingly distressed likeness. The innermost figures are composed of bone rather than painted wood. The thirty-first opening revealed a miniature identification badge bearing the name of the employee conducting the examination.",
        100
    );

    // ========================================================
    //                      AX045
    // ========================================================

    anomalyCatalog.emplace_back(
        45,
        "The Hazard Notice",
        "A traffic cone manifests ahead of facility hazards, reducing recorded accidents by 88 percent. It has remained outside the dormitory entrance since Monday despite repeated inspections finding no fault. Personnel have relocated to their offices. Facilities has not determined whether the cone is warning against entering or leaving the dormitory.",
        100
    );

    // ========================================================
    //                      AX046
    // ========================================================

    anomalyCatalog.emplace_back(
        46,
        "The Dispensary",
        "A vending machine dispenses objects corresponding to recipients' needs within the following hour without accepting payment. Users report minor sleep loss; disregarding its selections consistently proves regrettable. A shovel dispensed to Technician Ruiz was used for gardening. Eleven further shovels have since been issued. No corresponding gardening requests are on record.",
        100
    );

    // ========================================================
    //                      AX047
    // ========================================================

    anomalyCatalog.emplace_back(
        47,
        "The Last Call",
        "A disconnected loudspeaker in Stairwell S-4 summons personnel by full name to a nonexistent front desk. Seven respondents returned two hours later without recollection of their destination, each wearing a blank visitor sticker. At 04:12 the speaker issued a facility-wide summons. It announced that the visitor had arrived.",
        100
    );

    // ========================================================
    //                      AX048
    // ========================================================

    anomalyCatalog.emplace_back(
        48,
        "The Motion to Adjourn",
        "The chair at the head of Conference Room C-3 departs for the break room whenever a meeting exceeds forty-five minutes, transporting its occupant unharmed. Meeting duration has decreased by 61 percent. One meeting was interrupted after four minutes. Review of the minutes confirmed that the meeting served no operational purpose.",
        100
    );

    // ========================================================
    //                      AX049
    // ========================================================

    anomalyCatalog.emplace_back(
        49,
        "The Deep Freeze",
        "An unpowered chest freezer contains a frozen adult whose dental records match an active technician. Defrosting the unit causes a corresponding decrease in the technician's body temperature. New exterior handprints match the same employee, who denies visiting the freezer. The prints appear regardless of the technician's recorded location.",
        100
    );

    // ========================================================
    //                      AX050
    // ========================================================

    anomalyCatalog.emplace_back(
        50,
        "The Outline",
        "A human-shaped aperture in Corridor C-4 absorbs light, sound and probes without measurable return. A dark figure within it normally assumes the outline of the nearest employee. The aperture recently retained one employee's shape after their departure. That employee remains unaccounted for. Subsequent visitors no longer alter the outline.",
        100
    );

    // ========================================================
    //                      AX051
    // ========================================================

    anomalyCatalog.emplace_back(
        51,
        "The Mooring",
        "A marine anchor hangs above the floor of Sublevel 6, nine hundred kilometers inland. Its tensioned chain extends through every upper floor before disappearing into clear sky. On 2026-11-21 the chain briefly slackened and then tightened several links shorter. The anchor's position remains unchanged. Whatever it secures appears to be drawing nearer.",
        100
    );

    // ========================================================
    //                      AX052
    // ========================================================

    anomalyCatalog.emplace_back(
        52,
        "The Pupil",
        "A black sphere in Observation Dome D-0 registers as an absence rather than a physical object. Ten researchers missing since 1994 orbit it without aging, completing a rotation every thirty-one hours. An eleventh figure has joined them wearing a visitor badge dated today. Access records show no corresponding admission.",
        100
    );

    // ========================================================
    //                      AX053
    // ========================================================

    anomalyCatalog.emplace_back(
        53,
        "The Attendant",
        "A tall faceless figure is documented exclusively through indirect observation, including reflections, photographs and architectural models. Its apparent movements have consistently placed it in positions of future relevance rather than nearer to personnel. It was recently recorded inside the main entrance. A visitor registration form had been placed beside it.",
        100
    );

    // ========================================================
    //                      AX054
    // ========================================================

    anomalyCatalog.emplace_back(
        54,
        "The Absolution",
        "A confessional booth in the decommissioned chapel produces a voice that solicits accounts of future actions. Every recorded confession has subsequently occurred verbatim. A guard recently remained silent throughout the procedure. The voice thanked him for his honesty and granted forgiveness in advance. No confession was recorded.",
        100
    );

    // ========================================================
    //                      AX055
    // ========================================================

    anomalyCatalog.emplace_back(
        55,
        "The Saddled",
        "A fully saddled equine skeleton has stood in Stall 4 since 1962 without external support or detectable movement. The saddle remains warm. Its stirrups have gradually adjusted to accommodate a taller rider. Their current measurements correspond precisely to the Director. No riding appointment appears on the operational schedule.",
        100
    );

    // ========================================================
    //                      AX056
    // ========================================================

    anomalyCatalog.emplace_back(
        56,
        "The Water Damage",
        "A human-shaped water stain persists on the ceiling of Corridor B-8 despite thirty replacements of the affected tiles. The liquid is warm and mildly saline. Each recurrence shifts the outline closer to the stairwell. The only structure above the ceiling is the roof. No corresponding movement has been detected there.",
        100
    );

    // ========================================================
    //                      AX057
    // ========================================================

    anomalyCatalog.emplace_back(
        57,
        "The Safety Mascot",
        "A retired safety mascot costume remains seated in Store Room S-3. Its interior is empty when opened, but blinking eyes appear when it is closed. It occupies progressively nearer positions in every safety training video recorded since 1988. During the latest fire drill, the personnel count exceeded the roster by one. Its chair was empty.",
        100
    );

    // ========================================================
    //                      AX058
    // ========================================================

    anomalyCatalog.emplace_back(
        58,
        "The Reflected Door",
        "The mirror in Dormitory Room 22 depicts a second doorway absent from the physical room. A dark figure advances through that doorway by one step each night. Direct inspection reveals only a wall. The most recent reflection showed the figure inside the room, beside an occupied bed. The resident was standing at the mirror.",
        100
    );

    // ========================================================
    //                      AX059
    // ========================================================

    anomalyCatalog.emplace_back(
        59,
        "The Choir of Glass",
        "A formation of crystalline figures transmits synchronized thoughts despite lacking detectable cognitive activity. Researchers exposed to the formation independently transcribe identical phrases. Recent transmissions include observations of the researchers themselves. The formation refers to them collectively as the remaining voices.",
        100
    );

    // ========================================================
    //                      AX060
    // ========================================================

    anomalyCatalog.emplace_back(
        60,
        "The Front Row",
        "An unidentified seated figure has attended every all-hands meeting in Assembly Hall A since 1962. Cameras lose its image when proceedings begin, although nearby personnel continue to sense its presence. On 2026-11-27 the podium microphone activated without a scheduled meeting. The figure stood for the first recorded time.",
        100
    );

    // ========================================================
    //                      AX061
    // ========================================================

    anomalyCatalog.emplace_back(
        61,
        "The Night Shift",
        "A mop bucket traverses empty corridors after hours, leaving cleaned floors and wet footprints that terminate at solid walls. No operator has been observed. The footprints end progressively nearer the personnel quarters. Cleaning schedules now include rooms that have not been assigned to any employee.",
        100
    );

    // ========================================================
    //                      AX062
    // ========================================================

    anomalyCatalog.emplace_back(
        62,
        "The Suggestion Box",
        "A wooden suggestion box contains a visible eye and implements submitted requests literally, regardless of feasibility. Four unidentified employees remain stationed behind it awaiting instructions. No employment records exist for them. The box has recently begun producing completed suggestion forms in the handwriting of personnel who submitted nothing.",
        100
    );

    // ========================================================
    //                      AX063
    // ========================================================

    anomalyCatalog.emplace_back(
        63,
        "The Exit Sign",
        "An illuminated exit sign directs personnel toward a doorway absent from all architectural plans. Footprints beyond the threshold have no corresponding return tracks. The pictogram occasionally turns toward approaching observers. Its direction of travel has recently changed. The arrow has not.",
        100
    );

    // ========================================================
    //                      AX064
    // ========================================================

    anomalyCatalog.emplace_back(
        64,
        "The Unfinished Saint",
        "A suspended porcelain figure is surrounded by disconnected geometric halos. Each interruption in facility power produces alterations to its appearance. Restoration of power does not reverse these changes. Researchers have begun comparing successive photographs to determine whether the alterations constitute a sequence. The figure appears increasingly complete.",
        100
    );

    // ========================================================
    //                      AX065
    // ========================================================

    anomalyCatalog.emplace_back(
        65,
        "The Spare Suit",
        "An unissued protective suit remains warm and exhibits rhythmic condensation inside its visor despite an empty interior. Handprints periodically appear on the inner surface. Inventory records continue to classify it as available equipment. Its identification tag has recently acquired an employee number that has not yet been issued.",
        100
    );

    // ========================================================
    //                      AX066
    // ========================================================

    anomalyCatalog.emplace_back(
        66,
        "The Lot Keeper",
        "An antlered figure occupies the far end of the personnel parking lot beneath a light pole. Each night it advances one row toward the building. Security footage places it in Row 14 at the beginning of the month. The lot contains fifteen rows. Its current position cannot be reconciled with the number of nights elapsed.",
        100
    );

    // ========================================================
    //                      AX067
    // ========================================================

    anomalyCatalog.emplace_back(
        67,
        "The Lost Commute",
        "An unscheduled bus arrives at a rural shelter at 03:17 without a driver. All visible passengers face the empty bench. The facility appears on its route map despite having no registered public transport connection. The timetable lists no departure time from the facility.",
        100
    );

    // ========================================================
    //                      AX068
    // ========================================================

    anomalyCatalog.emplace_back(
        68,
        "The Nepotist",
        "A smaller entity exhibits the mannerisms and behavior of AX007, including the use of a clipboard and a crudely constructed mask. It shadows personnel and produces laughter at inappropriate moments. Researchers suspect a direct relationship between the entities. Its clipboard contains several names already present on the larger entity's records, written in noticeably less practiced handwriting.",
        100
    );

    // ========================================================
    //                      AX069
    // ========================================================

    anomalyCatalog.emplace_back(
        69,
        "The Stairwell Dweller",
        "An elongated figure ascends the sublevel stairwell using its railings. It remains exactly one floor below the observer regardless of their movement or starting position. Personnel have increasingly opted for elevators. Stairwell cameras continue to record its ascent even when no observer is present.",
        100
    );

    // ========================================================
    //                      AX070
    // ========================================================

    anomalyCatalog.emplace_back(
        70,
        "The Future Shadow",
        "A freestanding silhouette reproduces the movements of individuals who have never entered the facility. Subsequent arrivals occasionally match its earlier behavior precisely. Several recorded sequences correspond to no identified person. The silhouette has begun performing the Director's daily routine before the operational day begins.",
        100
    );

    // ========================================================
    //                      AX071
    // ========================================================

    anomalyCatalog.emplace_back(
        71,
        "The Honeycomb",
        "A formally dressed humanoid possesses a waxlike honeycomb in place of a face, with eyes occupying individual cells. The number of occupied cells increases over time. Each eye appears to track a different observer. Researchers have been unable to determine what the unoccupied cells are waiting to observe.",
        100
    );

    // ========================================================
    //                      AX072
    // ========================================================

    anomalyCatalog.emplace_back(
        72,
        "The Hand Tree",
        "A dead tree beyond the perimeter fence bears hand-shaped growths at the ends of its branches. These respond to passing night patrols with deliberate waves. One recently displayed a wedding band matching that of a facility employee. The employee's own ring remains in their possession.",
        100
    );

    // ========================================================
    //                      AX073
    // ========================================================

    anomalyCatalog.emplace_back(
        73,
        "The Hourglass Worm",
        "A segmented organism consists of linked hourglasses whose sand flows upward. Nearby clocks reverse their progression during its passage. Newly formed segments bear dates one day ahead of the current calendar. The organism has never been observed producing a segment dated in the past. Its oldest segment remains unidentified.",
        100
    );

    // ========================================================
    //                      AX074
    // ========================================================

    anomalyCatalog.emplace_back(
        74,
        "The Pacer",
        "An unidentified quadrupedal figure accompanies vehicles traveling along Route 9 regardless of speed. It maintains visual contact with occupants and displays a persistent smile. No fatigue has been observed. Witnesses report that its expression changes when the vehicle begins to slow.",
        100
    );

    // ========================================================
    //                      AX075
    // ========================================================

    anomalyCatalog.emplace_back(
        75,
        "The Jointed Man",
        "An elongated humanoid with unusually articulated limbs appears above the power lines along Route 9 during dense fog. Vehicles associated with sightings have subsequently been found unoccupied with their headlights operating. No corresponding pedestrian tracks have been identified. The figure has never been recorded traveling along the road itself.",
        100
    );

    // ========================================================
    //                      AX076
    // ========================================================

    anomalyCatalog.emplace_back(
        76,
        "The Burn Notice",
        "An unplugged chrome toaster processes inserted objects and marks the resulting toast with symbols reflecting the user's day. Staff surveys indicate 98 percent accuracy. Unfavorable readings produce an unsolicited second slice. One favorable reading corresponded to a technician's undisclosed family news. The mechanism by which the appliance obtains personal information remains unknown.",
        100
    );

    // ========================================================
    //                      AX077
    // ========================================================

    anomalyCatalog.emplace_back(
        77,
        "The Rubber Debugging Duck",
        "A yellow rubber duck corrects software defects following verbal explanations, without recorded modifications to source code. It has begun identifying defects in programs not yet written. Its reflection occasionally moves independently. A recent correction resolved an error that existed only in the researcher's description of the problem.",
        100
    );

    // ========================================================
    //                      AX078
    // ========================================================

    anomalyCatalog.emplace_back(
        78,
        "The Sleepwalkers",
        "Personnel residing on site periodically enter the reservoir while asleep, proceeding in single file. No shared recollection of the event has been established. In every recorded procession, one participant turns toward the observer. The individual occupying that position varies, but the gesture is identical.",
        100
    );

    // ========================================================
    //                      AX079
    // ========================================================

    anomalyCatalog.emplace_back(
        79,
        "The Isolation Tent",
        "A quarantine tent in Isolation Bay 2 displays a tall, many-armed silhouette despite containing only an empty cot when opened. Patients treated there recover unusually rapidly and report an unfamiliar sensation in one arm. Each recovery corresponds to an additional limb in the silhouette. The current count no longer corresponds to the number of recent admissions.",
        100
    );

    // ========================================================
    //                      AX080
    // ========================================================

    anomalyCatalog.emplace_back(
        80,
        "The Hunting Trophy",
        "A mounted antlered head with a humanlike face has occupied the Officers' Lounge since 1962. Its antlers gain one point annually. Night personnel report breathing and quiet recitations of employee names. Its previously blank brass plate now displays the opening date of next autumn's hunting season. No corresponding event has been authorized.",
        100
    );

    // ========================================================
    //                      AX081
    // ========================================================

    anomalyCatalog.emplace_back(
        81,
        "The Skeletal Key",
        "The night janitor's key ring contains an additional key fashioned from a bone genetically identical to the janitor, who has no corresponding injury. The key increases in length monthly. A matching keyhole has appeared in a solid concrete wall on Sublevel 6. No door is present on either side.",
        100
    );

    // ========================================================
    //                      AX082
    // ========================================================

    anomalyCatalog.emplace_back(
        82,
        "The Unassigned Locker",
        "Changing Room C-2 contains five lockers despite an inventory of four. The unregistered locker reveals the observer's own face through a narrow opening. Adjacent padlocks reset to the most recent observer's birth date. The opening has begun narrowing. Records personnel have not established whether the locker is acquiring an occupant or an owner.",
        100
    );

    // ========================================================
    //                      AX083
    // ========================================================

    anomalyCatalog.emplace_back(
        83,
        "The Air Return",
        "The return-air grate in Dormitory Corridor D-2 contains an increasing number of pale fingers. The ventilation system reverses airflow at night, and residents report the sensation of nearby breathing. A welded cover failed to conceal the phenomenon. One resident identified a duplicate of her own wedding ring among the fingers.",
        100
    );

    // ========================================================
    //                      AX084
    // ========================================================

    anomalyCatalog.emplace_back(
        84,
        "The Bait Hook",
        "A fishing line descends through an intact ceiling above Conference Room 4. Its hook carries a different personnel badge each week. During a recent budget meeting the line retracted approximately one meter. The attached badge matched the Director's current credentials. Both badges remain valid in the access system.",
        100
    );

    // ========================================================
    //                      AX085
    // ========================================================

    anomalyCatalog.emplace_back(
        85,
        "The ID Orchard",
        "A leafless tree in the sealed Atrium Garden produces a warm duplicate identification badge for each new employee. Badges descend gradually and eventually fall, preceding their owners' departure within a week. Supporting the branches does not alter this process. The lowest branch now hangs almost against the floor.",
        100
    );

    // ========================================================
    //                      AX086
    // ========================================================

    anomalyCatalog.emplace_back(
        86,
        "The Access Hatch",
        "A sealed ceiling hatch above Corridor D-7 periodically opens to reveal a silent observer. Residents hear their own conversations repeated from within the ceiling. A recent repetition preceded the original conversation by several hours. The speaker later reproduced the phrase verbatim without recalling having heard it.",
        100
    );

    // ========================================================
    //                      AX087
    // ========================================================

    anomalyCatalog.emplace_back(
        87,
        "The Sinew",
        "A suspended fibrous mass in Lab 7 maintains increasing tension across strands anchored to the room's corners. Internal movement suggests ongoing growth. Sampling has been discontinued following an unexplained incident involving the previous researcher. The overturned stool remains beneath the mass. Its position changes slightly between inspections.",
        100
    );

    // ========================================================
    //                      AX088
    // ========================================================

    anomalyCatalog.emplace_back(
        88,
        "The Unfinished Man",
        "An incomplete humanoid reproduces Officer Danes' gait, uniform and habitual movements with increasing accuracy. Its appearance improves weekly. Officer Danes has recently submitted several absence notifications. Personnel have been unable to authenticate which individual submitted them. Both versions are listed as having valid credentials.",
        100
    );

    // ========================================================
    //                      AX089
    // ========================================================

    anomalyCatalog.emplace_back(
        89,
        "The Tenant Upstairs",
        "An entity in an empty room extends its neck through an opening in the ceiling, while its head remains visible through an unrelated crack. The space above is a locked storage closet. Inspection confirms the lock is engaged from within. No continuous anatomical path between the two openings has been established.",
        100
    );

    // ========================================================
    //                      AX090
    // ========================================================

    anomalyCatalog.emplace_back(
        90,
        "The Breaker",
        "A slender entity inhabits the main electrical panel and consumes electrical current. Resulting brownouts consistently affect the containment chamber assessed as presenting the greatest risk. Replacement components exhibit unexplained damage by morning. The entity's selection of circuits appears to reflect changes in containment assessments before they are published.",
        100
    );

    // ========================================================
    //                      AX091
    // ========================================================

    anomalyCatalog.emplace_back(
        91,
        "The Dinner Guest",
        "A silent humanoid occupies the head of the cafeteria table during the night shift, holding silverware without consuming food. Each night an additional chair is drawn farther from the table. Personnel are instructed not to accept seating or express hunger in its presence. The entity continues to prepare places for guests.",
        100
    );

    // ========================================================
    //                      AX092
    // ========================================================

    anomalyCatalog.emplace_back(
        92,
        "The Static Congregation",
        "Security monitors display a single grinning face regardless of camera input. Subsequent images depict events that have not yet occurred. Following the failure of a central monitor in Security Office B, personnel observed movement extending beyond the screen. The remaining monitors have begun displaying the damaged unit from inside the room.",
        100
    );

    // ========================================================
    //                      AX093
    // ========================================================

    anomalyCatalog.emplace_back(
        93,
        "The Gestalt",
        "A composite entity remains beneath the functioning light in Storage Hall 3. Its recognizable features correspond to missing personnel, including an unidentified employee holding a blank badge. It reaches toward observers entering the illuminated area. Researchers interpret its behavior as a request for assistance. The precise nature of that assistance remains uncertain.",
        100
    );

    // ========================================================
    //                      AX094
    // ========================================================

    anomalyCatalog.emplace_back(
        94,
        "The Sorry Void",
        "A small black hole with conspicuously large eyes previously consumed Sublevel 2. It now delivers wilted flowers to the containment office each morning. No restoration of the missing sublevel has occurred. The apology has been formally accepted. The entity continues to bring flowers regardless.",
        100
    );

    // ========================================================
    //                      AX095
    // ========================================================

    anomalyCatalog.emplace_back(
        95,
        "The Recursion Hall",
        "A corridor contains indefinitely repeated architectural sections, each occupied by an identical figure. Movement in either direction produces no measurable progress. Each observation places the nearest figure one doorway closer. Researchers have been unable to identify the original corridor or establish whether the observers themselves are being repeated.",
        100
    );

    // ========================================================
    //                      AX096
    // ========================================================

    anomalyCatalog.emplace_back(
        96,
        "The Recirculation",
        "A skull-shaped aerosol formation inhabits the ventilation system and replaces normal air with a chemically unclassified substitute. Personnel on affected levels report identical nightmares. Ventilation records indicate reversed respiratory patterns. Recent recordings suggest the system is maintaining a breathing rhythm even when its fans are disabled.",
        100
    );

    // ========================================================
    //                      AX097
    // ========================================================

    anomalyCatalog.emplace_back(
        97,
        "The Nighttime Visitor",
        "A skeletal figure appears against residential windows viewed after midnight, including windows facing solid concrete. It displays a fixed smile and demonstrates knowledge of observers' names. No exterior access route has been identified. Witnesses consistently report that the figure appears to recognize them before they recognize it.",
        100
    );

    // ========================================================
    //                      AX098
    // ========================================================

    anomalyCatalog.emplace_back(
        98,
        "The Counting Hands",
        "A crouching, headless entity displays numerical values using its numerous hands. The configuration changes once per operational day, and the aggregate value decreases. No corresponding event has been identified. Researchers have confirmed that the sequence does not correspond to the facility calendar. The count continues.",
        100
    );

    // ========================================================
    //                      AX099
    // ========================================================

    anomalyCatalog.emplace_back(
        99,
        "The Null Shepherd",
        "A towering antlered figure carrying a staff is accompanied by kneeling former D-class personnel. The followers have no recollection of joining the procession and do not respond to requests to stand. Their number remains under observation. The figure occasionally pauses and turns toward an unoccupied position at the end of the line.",
        100
    );

    // ========================================================
    //                      AX100
    // ========================================================

    anomalyCatalog.emplace_back(
        100,
        "The Stitched Sun",
        "A black solar body is visible exclusively from within the containment wing. A mouthlike opening across its surface is held closed by a series of stitches. Daily observations confirm progressive loosening. No corresponding change has been detected in the ordinary sky. Researchers have not established whether the stitches are retaining the object or something within it.",
        100
    );

    // Initialize discovery pools after all master anomaly
    // definitions have been constructed.
    initializeDiscoveryPools();

    // Verify the integrity of all discovery pools.
    if (!validateDiscoveryPools())
    {
        throw std::logic_error(
            "Anomaly database discovery pool validation failed."
        );
    }

    // Mark the master catalog as successfully initialized.
    catalogInitialized = true;

}


// Initialize the configurable anomaly discovery pools.
void AnomalyDatabase::initializeDiscoveryPools()
{
    // ================= Standard Discovery ==================

    standardDiscoveryPool.reserve(30);

    const int standardIDs[] =
    {
        3, 6, 9, 11, 12,
        14, 16, 22, 24, 25,
        26, 28, 29, 30, 31,
        38, 41, 45, 46, 48,
        55, 57, 61, 65, 66,
        67, 72, 74, 76, 77
    };

    for (int anomalyID : standardIDs)
    {
        if (!assignAnomalyToDiscoveryPool(
            anomalyID, DiscoveryPool::Standard))
        {
            throw std::logic_error(
                "Standard discovery pool assignment failed."
            );
        }
    }

    // ================= Intelligence Discovery ==============

    intelligenceDiscoveryPool.reserve(50);

    const int intelligenceIDs[] =
    {
        4, 10, 15, 18, 20,
        21, 32, 33, 34, 35,
        37, 42, 43, 44, 47,
        49, 50, 51, 52, 54,
        56, 58, 59, 60, 62,
        63, 64, 69, 71, 73,
        75, 78, 79, 80, 81,
        82, 83, 84, 85, 86,
        87, 88, 89, 90, 91,
        93, 95, 96, 97, 98
    };

    for (int anomalyID : intelligenceIDs)
    {
        if (!assignAnomalyToDiscoveryPool(
            anomalyID, DiscoveryPool::Intelligence))
        {
            throw std::logic_error(
                "Intelligence discovery pool assignment failed."
            );
        }
    }

    // ================= Narrative Discovery =================

    narrativeDiscoveryPool.reserve(17);

    const int narrativeIDs[] =
    {
        5, 7, 13, 17, 19,
        23, 27, 36, 39, 40,
        53, 68, 70, 92, 94,
        99, 100
    };

    for (int anomalyID : narrativeIDs)
    {
        if (!assignAnomalyToDiscoveryPool(
            anomalyID, DiscoveryPool::Narrative))
        {
            throw std::logic_error(
                "Narrative discovery pool assignment failed."
            );
        }
    }
}


// Return the standard discovery pool.
const std::vector<const Anomaly*>&
AnomalyDatabase::getStandardDiscoveryPool() const
{
    return standardDiscoveryPool;
}

// Return the intelligence-exclusive discovery pool.
const std::vector<const Anomaly*>&
AnomalyDatabase::getIntelligenceDiscoveryPool() const
{
    return intelligenceDiscoveryPool;
}

// Return the shared narrative discovery pool.
const std::vector<const Anomaly*>&
AnomalyDatabase::getNarrativeDiscoveryPool() const
{
    return narrativeDiscoveryPool;
}

// Determine whether an anomaly is restricted from discovery pools.
bool AnomalyDatabase::isRestrictedDiscoveryAnomaly(
    int anomaly_id
) const
{
    switch (anomaly_id)
    {
    case 0:
    case 1:
    case 2:
    case 8:
        return true;

    default:
        return false;
    }
}


// Determine whether an anomaly already belongs to a discovery pool.
bool AnomalyDatabase::isAnomalyAssignedToDiscoveryPool(
    int anomaly_id
) const
{
    // Check the standard discovery pool.
    for (const Anomaly* anomaly : standardDiscoveryPool)
    {
        if (anomaly != nullptr &&
            anomaly->getAnomalyId() == anomaly_id)
        {
            return true;
        }
    }

    // Check the intelligence discovery pool.
    for (const Anomaly* anomaly : intelligenceDiscoveryPool)
    {
        if (anomaly != nullptr &&
            anomaly->getAnomalyId() == anomaly_id)
        {
            return true;
        }
    }

    // Check the narrative discovery pool.
    for (const Anomaly* anomaly : narrativeDiscoveryPool)
    {
        if (anomaly != nullptr &&
            anomaly->getAnomalyId() == anomaly_id)
        {
            return true;
        }
    }

    return false;
}


// Validate and assign an anomaly to a discovery pool.
bool AnomalyDatabase::assignAnomalyToDiscoveryPool(
    int anomaly_id,
    DiscoveryPool pool
)
{
    // Reject restricted anomaly assignments.
    if (isRestrictedDiscoveryAnomaly(anomaly_id))
    {
        return false;
    }

    // Retrieve the anomaly from the master catalog.
    const Anomaly* anomaly = getAnomalyById(anomaly_id);

    // Reject anomalies that do not exist in the master catalog.
    if (anomaly == nullptr)
    {
        return false;
    }

    // Reject duplicate discovery pool membership.
    if (isAnomalyAssignedToDiscoveryPool(anomaly_id))
    {
        return false;
    }

    // Assign the anomaly to the requested discovery pool.
    switch (pool)
    {
    case DiscoveryPool::Standard:
        standardDiscoveryPool.push_back(anomaly);
        return true;

    case DiscoveryPool::Intelligence:
        intelligenceDiscoveryPool.push_back(anomaly);
        return true;

    case DiscoveryPool::Narrative:
        narrativeDiscoveryPool.push_back(anomaly);
        return true;

    default:
        return false;
    }
}


// Verify the integrity of all discovery pools.
bool AnomalyDatabase::validateDiscoveryPools() const
{
    // Track anomaly IDs across all discovery pools.
    std::unordered_set<int> assignedAnomalyIDs;

    // Collect references to all three discovery pools.
    const std::vector<const Anomaly*>* discoveryPools[] =
    {
        &standardDiscoveryPool,
        &intelligenceDiscoveryPool,
        &narrativeDiscoveryPool
    };

    // Validate each discovery pool.
    for (const auto* pool : discoveryPools)
    {
        // Validate each anomaly pointer.
        for (const Anomaly* anomaly : *pool)
        {
            // Reject null pointers.
            if (anomaly == nullptr)
            {
                return false;
            }

            // Verify that the pointer references an object
            // owned by the master anomaly catalog.
            bool belongsToCatalog = false;

            for (const Anomaly& catalogAnomaly : anomalyCatalog)
            {
                if (&catalogAnomaly == anomaly)
                {
                    belongsToCatalog = true;
                    break;
                }
            }

            // Reject pointers outside the master catalog.
            if (!belongsToCatalog)
            {
                return false;
            }

            // Retrieve the validated anomaly ID.
            const int anomalyID = anomaly->getAnomalyId();

            // Reject restricted anomaly assignments.
            if (isRestrictedDiscoveryAnomaly(anomalyID))
            {
                return false;
            }

            // Reject duplicate membership within or across pools.
            if (!assignedAnomalyIDs.insert(anomalyID).second)
            {
                return false;
            }
        }
    }

    // All discovery pools passed integrity validation.
    return true;
}
