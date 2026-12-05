#include "AnomalyDatabase.h"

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
    // Clear any existing catalog entries.
    anomalyCatalog.clear();

    // Prevent duplicate catalog entries.
    if (containsAnomaly(1) || containsAnomaly(2))
    {
        return;
    }

    // ========================================================
    //                      AX000
    // ========================================================

    anomalyCatalog.emplace_back(
        0,
        "Appleman",
        "A bearded man in a plaid shirt is found standing in "
        "server rooms, smiling, his hands held in a heart shape. "
        "He wears a headset that is not connected to anything. "
        "Every screen in the room shows his face. He insists "
        "the facility is a simulation he built for a class.",
        100
    );

    // ========================================================
    //                      AX001
    // ========================================================

    anomalyCatalog.emplace_back(
        1,
        "The Whispering Archive",
        "Records Room 4 contains documents the facility has produced, "
        "including some it hasn't produced yet. Its shelves whisper "
        "constantly. Staff who listen long enough begin knowing things "
        "beyond their clearance level, including things that have not "
        "happened. Books left open overnight appear to read whoever "
        "opens them next.",
        100
    );

    // ========================================================
    //                      AX002
    // ========================================================

    anomalyCatalog.emplace_back(
        2,
        "The Forgotten Signal",
        "An anomalous transmission originating from a tower demolished "
        "in 1971, first detected in 1974. Every receiver picks it up, "
        "even when unplugged. After hearing it three times, listeners "
        "hear someone calling their name from far away."
        "The signal appears to be getting closer.",
        100
    );

    // ========================================================
    //                      AX003
    // ========================================================

    anomalyCatalog.emplace_back(
        3,
        "The Still Tenant",
        "An entity that always appears in the corner of a room, "
        "regardless of the room's construction. It never moves "
        "while observed, although surveillance cameras suggest otherwise.",
        100
    );

    // ========================================================
    //                      AX004
    // ========================================================

    anomalyCatalog.emplace_back(
        4,
        "The Shifting Corridor",
        "Corridor 7-East constantly changes length and configuration. "
        "Doors exchange positions, room numbers repeat or disappear, "
        "and measurements vary wildly. The walls have begun moving "
        "closer together, creating the impression that the corridor "
        "is swallowing its occupants.",
        100
    );

    // ========================================================
    //                      AX005
    // ========================================================

    anomalyCatalog.emplace_back(
        5,
        "The Unwound",
        "A humanoid figure composed of tangled black wire, continuously "
        "unraveling from the bottom upward. Its strands have appeared "
        "inside facility walls, sealed cables, and even a researcher's "
        "sleeve. It is spreading rather than shrinking.",
        100
    );

    // ========================================================
    //                      AX006
    // ========================================================

    anomalyCatalog.emplace_back(
        6,
        "The Folded Passenger",
        "An entity occupying Elevator 2, which always seems to be "
        "the elevator that arrives. It fills the entire car and has "
        "joints unlike those of a human. It never exits or attacks, "
        "but watches passengers throughout the ride. The elevator has "
        "begun stopping between floors B3 and B4.",
        100
    );

    // ========================================================
    //                      AX007
    // ========================================================

    anomalyCatalog.emplace_back(
        7,
        "The New Hire",
        "A small figure with a sack over its head and a stitched smile. "
        "It appeared during orientation carrying a clipboard and valid "
        "identification, despite having no application on record. "
        "Staff it shadows for more than a week begin forgetting their "
        "own names, which subsequently appear on its clipboard.",
        100
    );

    // ========================================================
    //                      AX008
    // ========================================================

    anomalyCatalog.emplace_back(
        8,
        "Asphodel",
        "A mysterious woman discovered inside the facility's oldest "
        "terminal, dealing cards from a unique 78-card ASCII deck. "
        "Her readings always come true within 72 hours, and none have "
        "been favorable. She never speaks. The final card in every "
        "reading remains face-down, and researchers who have attempted "
        "to reveal it can no longer explain what they saw.",
        100
    );

    // ========================================================
    //                      AX009
    // ========================================================

    anomalyCatalog.emplace_back(
        9,
        "The Orphaned Vigilante",
        "Recovered from a Sublevel 1 maintenance shaft wearing a "
        "costume made from stolen uniforms and a laboratory curtain. "
        "It believes the facility is its city and its inhabitants are "
        "criminals. It patrols at night and apprehends staff for "
        "imaginary crimes. Its handwritten confessions are always "
        "accurate about something, despite its contradictory history.",
        100
    );

    // ========================================================
    //                      AX010
    // ========================================================

    anomalyCatalog.emplace_back(
        10,
        "The Kneeling Ones",
        "Seven staff members entered Storage Room 12 at 3:14 AM and "
        "knelt facing a wall. They remain motionless, with normal "
        "pulses and no apparent pain. Something on the opposite side "
        "of the wall has pressed back with an enormous hand. The "
        "cracks grow longer daily, and the number of affected staff "
        "increases by one each day.",
        100
    );

    // ========================================================
    //                      AX011
    // ========================================================

    anomalyCatalog.emplace_back(
        11,
        "The Grasping Shroud",
        "An entity living above the ceiling tiles in the old "
        "administrative offices. Whenever a light flickers, it "
        "lowers itself farther into the room. It does not attack, "
        "but holds objects and people who stay late. Whatever it "
        "takes does not return.",
        100
    );

    // ========================================================
    //                      AX012
    // ========================================================

    anomalyCatalog.emplace_back(
        12,
        "The Screaming Hive",
        "A swarm of black flies that consistently forms the shape "
        "of a human face with its mouth open. It makes no sound "
        "until someone listens closely. Researchers recognize the "
        "voice in their recordings, but each hears a different "
        "voice from everyone else.",
        100
    );

    // ========================================================
    //                      AX013
    // ========================================================

    anomalyCatalog.emplace_back(
        13,
        "The Faceless Watcher",
        "An enormous eye suspended from the security office ceiling "
        "by roots growing into the walls. Every facility monitor "
        "now displays the eye looking back. Security reports "
        "indicate that it sees everything, and increasingly seems "
        "to see events before they happen.",
        100
    );

    // ========================================================
    //                      AX014
    // ========================================================

    anomalyCatalog.emplace_back(
        14,
        "The Hungry Shadow",
        "A shadow on the wall of Corridor 5 with no person casting "
        "it. It reaches toward nearby objects and people, but its "
        "fingers initially pass through everything. Each night, "
        "its fingers become slightly more solid.",
        100
    );

    // ========================================================
    //                      AX015
    // ========================================================

    anomalyCatalog.emplace_back(
        15,
        "The Void Well",
        "A round, bottomless shaft in the floor of Sealed Room 8, "
        "chained shut from all four walls. It exhales darkness "
        "and carries whispers upward. The chains were installed "
        "after the first expedition and are bolted from inside "
        "the room.",
        100
    );

    // ========================================================
    //                      AX016
    // ========================================================

    anomalyCatalog.emplace_back(
        16,
        "The Unit & Its Supervisor",
        "A robot vacuum with a black cat riding on top. The vacuum "
        "deliberately spreads debris into patterns instead of "
        "cleaning. The cat determines its route, and researchers "
        "suspect the resulting debris trails are maps.",
        100
    );

    // ========================================================
    //                      AX017
    // ========================================================

    anomalyCatalog.emplace_back(
        17,
        "Hinders",
        "A former programming instructor haunted by students who "
        "preferred throwing code at problems without understanding "
        "them. He now throws it back. He can travel rapidly across "
        "affected surfaces. A whiteboard can pacify him, at which "
        "point he begins explaining. Researchers are advised to "
        "take notes.",
        100
    );

    // ========================================================
    //                      AX018
    // ========================================================

    anomalyCatalog.emplace_back(
        18,
        "The Spliced Drifter",
        "An entity that floats through corridors in disconnected "
        "pieces that do not quite align. People who pass through "
        "it emerge physically unharmed but temporally or "
        "sequentially displaced, experiencing memories from the "
        "future or delayed movements. It appears to be searching "
        "for a missing piece lost during a teleporter experiment.",
        100
    );

    // ========================================================
    //                      AX019
    // ========================================================

    anomalyCatalog.emplace_back(
        19,
        "The Memory Thief",
        "An entity that visits sleeping staff and extracts something "
        "from them using a thin white thread. Victims wake rested "
        "and pleasant but gradually lose pieces of their identity, "
        "beginning with birthdays and passwords and eventually "
        "forgetting their own names. Researchers suspect it is "
        "collecting pieces of a face of its own.",
        100
    );

    // ========================================================
    //                      AX020
    // ========================================================

    anomalyCatalog.emplace_back(
        20,
        "The Submerged",
        "An enormous presence beneath the flooded reservoir in "
        "Sublevel 3. Although the water is twelve feet deep, "
        "sonar indicates that the reservoir extends much farther "
        "down. Something enormous rests below the surface and "
        "rises slightly toward light. The water level increases "
        "by half an inch every week.",
        100
    );

    // ========================================================
    //                      AX021
    // ========================================================

    anomalyCatalog.emplace_back(
        21,
        "Shieldbiter",
        "Nobody admits to bringing the comic into the staff living "
        "quarters. SHIELDBITER #7 was the final issue of a series "
        "cancelled decades ago. It turned up in a bunk-room "
        "footlocker on Sublevel 2, and its last page was blank "
        "where the hero should have been. The roar started that "
        "night. AX021 is the berserker from those pages. He's a "
        "massive bearded warrior in fur and war paint, and he "
        "holds a battle axe that has never left his hand. He is "
        "always aggressive, and his threat level is RED. Even so, "
        "he has never physically attacked an unarmed person. "
        "Anyone who approaches him with a weapon or a shield is "
        "issuing a challenge, and he has never turned one down. "
        "His battle cry goes through steel and concrete. Staff on "
        "the levels above and below hear it, and so does staff at "
        "the far end of the facility. In his first encounter with "
        "security, AX021 bit straight through an officer's riot "
        "shield. The officer wasn't hurt. The shield is still in "
        "evidence storage with a jaw-shaped piece missing.",
        100
    );

    // ========================================================
    //                      AX022
    // ========================================================

    anomalyCatalog.emplace_back(
        22,
        "Pop Goes",
        "A wooden jack-in-the-box with a star on the front and a "
        "crank on the side. Staff hear its tune playing at night. "
        "The crank doesn't turn. The lid has been opened just a "
        "crack, and a clawed hand reaches out through it. Each "
        "night the tune plays a few notes further than the night "
        "before. It has never reached the end of the song.",
        100
    );

    // ========================================================
    //                      AX023
    // ========================================================

    anomalyCatalog.emplace_back(
        23,
        "Nobody's It",
        "A girl stands in a corner with her hands over her eyes "
        "and counts out loud to ten. She is harmless. The tall "
        "thing that shows up in the nearest doorway while she "
        "counts is not. Containment staff have one job: never "
        "let her reach ten. She has started counting faster.",
        100
    );

    // ========================================================
    //                      AX024
    // ========================================================

    anomalyCatalog.emplace_back(
        24,
        "Loaner",
        "A white porcelain mask with hollow eyes, a smile that's "
        "too wide and a crack on its left cheek. Anyone who wears "
        "it is recognized by everyone they meet as someone those "
        "people loved and lost. Wearers stop taking it off, and "
        "after the ninth day they no longer can. The crack "
        "appeared on the cheek of its most recent wearer first.",
        100
    );

    // ========================================================
    //                      AX025
    // ========================================================

    anomalyCatalog.emplace_back(
        25,
        "The Late Reflection",
        "An antique floor mirror that shows a woman in a long "
        "dress standing with her back to the room. No one stands "
        "in front of the mirror. Each night she takes one step "
        "deeper into the glass. Staff who check the mirror alone "
        "say that when she finally reaches the back wall, she'll "
        "have to turn around.",
        100
    );

    // ========================================================
    //                      AX026
    // ========================================================

    anomalyCatalog.emplace_back(
        26,
        "The Keymonger",
        "A crow whose whole body is made of old iron keys, with "
        "one more held in its beak. Every key on it has opened "
        "something in the facility. Whenever a key goes missing, "
        "a new feather grows. Last month it grew a key that fits "
        "the main containment vault. It hasn't used it yet. It "
        "has been seen near the door.",
        100
    );

    // ========================================================
    //                      AX027
    // ========================================================

    anomalyCatalog.emplace_back(
        27,
        "The Headcount",
        "A figure in a hazmat suit with a solid black visor walks "
        "the facility at shift change, taking a headcount on its "
        "clipboard. Its total is always one higher than the number "
        "of staff on site. It has never explained the extra name. "
        "Last Tuesday its count matched the roster exactly, and "
        "nobody on that shift has been able to sleep since.",
        100
    );

    // ========================================================
    //                      AX028
    // ========================================================

    anomalyCatalog.emplace_back(
        28,
        "The Turndown",
        "Bed 31 in the dormitory always has a shape under the "
        "blanket, lying on its back. When the blanket is pulled "
        "back, nobody is there, but the mattress stays pressed "
        "down and warm. Housekeeping remakes the bed every "
        "morning, and the shape is back by noon. Residents of "
        "Room 31 now sleep in the chair. The last person to sleep "
        "in the bed, in 2023, said someone shifted over to make "
        "room for him. The slippers beside the bed are his size. "
        "He left the facility that spring, and his family say he "
        "never came home.",
        100
    );

    // ========================================================
    //                      AX029
    // ========================================================

    anomalyCatalog.emplace_back(
        29,
        "The Neighbor",
        "It's only ever seen in open-plan offices, looking over "
        "cubicle walls on a neck far too long to fit behind them. "
        "It has never spoken or come any closer. Staff who look "
        "up from their desks find it already watching, and they "
        "say it has been watching for a long time. The cubicle it "
        "hangs over is always the one assigned to the next new hire.",
        100
    );

    // ========================================================
    //                      AX030
    // ========================================================

    anomalyCatalog.emplace_back(
        30,
        "Exact Change",
        "A vending machine in the Sublevel 4 break room, stocked "
        "with human teeth, wristwatches and wedding rings. The "
        "coin slot is shaped like a mouth, and it won't take coins. "
        "Staff who are hungry enough to use it remember making a "
        "purchase, but not what they paid. Every ring in the "
        "machine has been claimed by a staff member who doesn't "
        "remember being married.",
        100
    );

    // ========================================================
    //                      AX031
    // ========================================================

    anomalyCatalog.emplace_back(
        31,
        "The Comfort Object",
        "A worn teddy bear with one missing eye and a zipper "
        "down its belly. Anyone who holds it sleeps deeply and "
        "without nightmares. In the morning, the teeth behind "
        "the zipper have one more row. Staff are not allowed "
        "to hold it. Staff keep asking to.",
        100
    );

    // ========================================================
    //                      AX032
    // ========================================================

    anomalyCatalog.emplace_back(
        32,
        "The Donated Organ",
        "A human heart floats in Specimen Jar SJ-0 in the Biology "
        "Archive. There is no donor record. It beats in exact time "
        "with the most recently hired staff member, and switches "
        "the moment a new hire badges in. On 2024-08-11 at 09:14 "
        "it stopped for 40 seconds. Every staff member was found "
        "alive, HR has no record of hiring anyone that morning, "
        "and the heart has kept the new rhythm ever since.",
        100
    );

    // ========================================================
    //                      AX033
    // ========================================================

    anomalyCatalog.emplace_back(
        33,
        "Wipe Your Feet",
        "A plain door at the end of the Sublevel 6 corridor. It "
        "has no handle on this side, and nobody has ever opened "
        "it. The row of shoes outside it gets one pair longer "
        "whenever a staff member goes missing, and every pair is "
        "lined up neatly with the laces tied. This morning's pair "
        "was child-sized. The facility has no children on staff.",
        100
    );

    // ========================================================
    //                      AX034
    // ========================================================

    anomalyCatalog.emplace_back(
        34,
        "The Aviary",
        "An ornate birdcage with a researcher inside, sitting on "
        "the perch and hugging their knees. The door has been open "
        "for six years and they haven't left. Their staff file says "
        "they're still on active duty, still sending emails and "
        "still at their desk. Nobody wants to be the one who asks "
        "which of them is real.",
        100
    );

    // ========================================================
    //                      AX035
    // ========================================================

    anomalyCatalog.emplace_back(
        35,
        "The Air Handler",
        "Whenever the corridor lights are off, a pair of eyes can "
        "be seen through a ventilation grate on Sublevel 4. The "
        "duct behind the grate was filled with concrete in 2011 "
        "and leads nowhere. For fourteen years every grate on the "
        "sublevel has breathed out together, once every six seconds, "
        "at body temperature. None of them ever breathed in. At "
        "02:40 on 2026-10-30, every grate on the sublevel breathed in.",
        100
    );

    // ========================================================
    //                      AX036
    // ========================================================

    anomalyCatalog.emplace_back(
        36,
        "The Scale Model",
        "A dollhouse in Archive Room R-7 is an exact model of the "
        "facility, correct down to the redacted floors. It has one "
        "lit room. A small doll stands in it, and the doll always "
        "matches whoever is alone in that room in the real building. "
        "A tall, thin figure with no face stands beside it. Staff "
        "who have been in the lit room report nothing unusual. The "
        "model's figure gets one room closer to the small doll every "
        "day, and its arm is now raised. Earlier this week the "
        "dollhouse grew a sixth floor that isn't on any blueprint, "
        "and its lights are on.",
        100
    );

    // ========================================================
    //                      AX037
    // ========================================================

    anomalyCatalog.emplace_back(
        37,
        "The Door is A Jar",
        "A door has appeared in the north wall of Corridor C-12, "
        "which was solid brick until 1999. It is always open "
        "exactly four centimetres. Nobody has ever seen it closed, "
        "and nobody has ever seen past the gap. On every inspection "
        "the fingers around its edge are a little longer and a "
        "little more numerous. The current count is nineteen, from "
        "knee height to the lintel. Personnel are instructed never "
        "to stand where the gap can see them. The door has started "
        "trying to open wider, very slowly, like someone being polite.",
        100
    );

    // ========================================================
    //                      AX038
    // ========================================================

    anomalyCatalog.emplace_back(
        38,
        "The Temper Tape",
        "A tape measure in the Facilities toolbox measures how "
        "much patience a person has left, in centimetres. Managers "
        "check it before giving bad news, and HR schedules hard "
        "conversations around it. The staff average is 140 cm on "
        "Monday and 12 cm by Friday afternoon. When it was pointed "
        "at the occupant of Containment Cell 9, it ran out 400 "
        "metres of tape. Then it curled into a question mark, "
        "because it doesn't know what that occupant is being "
        "patient for.",
        100
    );

    // ========================================================
    //                      AX039
    // ========================================================

    anomalyCatalog.emplace_back(
        39,
        "The Burn Notice",
        "An unplugged chrome toaster in the Sublevel 1 kitchenette "
        "toasts anything put into it, including paperwork and one "
        "stapler. Every slice comes out with a single burned mark "
        "rating the user's day so far: a star, a smiley face, a "
        "flat line or a frown. Staff surveys put its accuracy at "
        "98%. On bad days it toasts a second slice nobody asked for. "
        "On 2026-11-02 Dr. L. Brandt got a star. He hadn't told "
        "anyone that his daughter was born that morning.",
        100
    );

    // ========================================================
    //                      AX040
    // ========================================================

    anomalyCatalog.emplace_back(
        40,
        "The Handler",
        "A wooden marionette in a plain grey suit hangs in Lost "
        "Property Room L-2. Its strings run up through the ceiling "
        "tiles and keep going past the floor above. No blade has "
        "ever cut them. Whenever the marionette moves, someone "
        "somewhere in the facility makes the same movement without "
        "noticing. Researchers have logged 1,204 matching movements, "
        "and affected staff wake up with thin red lines around their "
        "wrists. On 2026-11-25 the marionette's strings went slack "
        "and it dropped to the floor. Every staff member said they "
        "felt lighter afterward. The strings still hang there with "
        "nothing attached, and they are still moving.",
        100
    );
}