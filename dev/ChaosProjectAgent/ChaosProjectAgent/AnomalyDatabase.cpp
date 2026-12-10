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
        "A bearded man in a plaid shirt is found standing in server rooms, smiling, his hands held in a heart shape. He wears a headset that is not connected to anything. Every screen in the room shows his face. He insists the facility is a simulation he built for a class. The Developer - The Simulation Engineer - The Friendly Face - The Alpha Anomaly - Subject Zero",
        100
    );

    // ========================================================
    //                      AX001
    // ========================================================

    anomalyCatalog.emplace_back(
        1,
        "The Whisper Archive",
        "Records Room 4 contains documents the facility has produced, including some it hasn't produced yet. Its shelves whisper constantly. Staff who listen long enough begin knowing things beyond their clearance level, including things that have not happened. Books left open overnight appear to read whoever opens them next.",
        100
    );

    // ========================================================
    //                      AX002
    // ========================================================

    anomalyCatalog.emplace_back(
        2,
        "The Forgotten Signal",
        "An anomalous transmission originating from a tower demolished in 1971, first detected in 1974. Every receiver picks it up, even when unplugged. After hearing it three times, listeners hear someone calling their name from far away. The signal appears to be getting closer.",
        100
    );

    // ========================================================
    //                      AX003
    // ========================================================

    anomalyCatalog.emplace_back(
        3,
        "The Still Tenant",
        "An entity that always appears in the corner of a room, regardless of the room's construction. It never moves while observed, although surveillance cameras suggest otherwise.",
        100
    );

    // ========================================================
    //                      AX004
    // ========================================================

    anomalyCatalog.emplace_back(
        4,
        "The Shifting Corridor",
        "Corridor 7-East constantly changes length and configuration. Doors exchange positions, room numbers repeat or disappear, and measurements vary wildly. The walls have begun moving closer together, creating the impression that the corridor is swallowing its occupants.",
        100
    );

    // ========================================================
    //                      AX005
    // ========================================================

    anomalyCatalog.emplace_back(
        5,
        "The Unwound",
        "A humanoid figure composed of tangled black wire, continuously unraveling from the bottom upward. Its strands have appeared inside facility walls, sealed cables, and even a researcher's sleeve. It is spreading rather than shrinking.",
        100
    );

    // ========================================================
    //                      AX006
    // ========================================================

    anomalyCatalog.emplace_back(
        6,
        "The Folded Passenger",
        "An entity occupying Elevator 2, which always seems to be the elevator that arrives. It fills the entire car and has joints unlike those of a human. It never exits or attacks, but watches passengers throughout the ride. The elevator has begun stopping between floors B3 and B4.",
        100
    );

    // ========================================================
    //                      AX007
    // ========================================================

    anomalyCatalog.emplace_back(
        7,
        "The New Hire",
        "A small figure with a sack over its head and a stitched smile. It appeared during orientation carrying a clipboard and valid identification, despite having no application on record. Staff it shadows for more than a week begin forgetting their own names, which subsequently appear on its clipboard.",
        100
    );

    // ========================================================
    //                      AX008
    // ========================================================

    anomalyCatalog.emplace_back(
        8,
        "Asphodel",
        "A mysterious woman discovered inside the facility's oldest terminal, dealing cards from a unique 78-card ASCII deck. Her readings always come true within 72 hours, and none have been favorable. She never speaks. The final card in every reading remains face-down, and researchers who have attempted to reveal it can no longer explain what they saw.",
        100
    );

    // ========================================================
    //                      AX009
    // ========================================================

    anomalyCatalog.emplace_back(
        9,
        "The Orphaned Vigilante",
        "Recovered from a Sublevel 1 maintenance shaft wearing a costume made from stolen uniforms and a laboratory curtain. It believes the facility is its city and its inhabitants are criminals. It patrols at night and apprehends staff for imaginary crimes. Its handwritten confessions are always accurate about something, despite its contradictory history.",
        100
    );

    // ========================================================
    //                      AX010
    // ========================================================

    anomalyCatalog.emplace_back(
        10,
        "The Kneeling Ones",
        "Seven staff members entered Storage Room 12 at 3:14 AM and knelt facing a wall. They remain motionless, with normal pulses and no apparent pain. Something on the opposite side of the wall has pressed back with an enormous hand. The cracks grow longer daily, and the number of affected staff increases by one each day.",
        100
    );

    // ========================================================
    //                      AX011
    // ========================================================

    anomalyCatalog.emplace_back(
        11,
        "The Grasping Shroud",
        "An entity living above the ceiling tiles in the old administrative offices. Whenever a light flickers, it lowers itself farther into the room. It does not attack, but holds objects and people who stay late. Whatever it takes does not return.",
        100
    );

    // ========================================================
    //                      AX012
    // ========================================================

    anomalyCatalog.emplace_back(
        12,
        "The Screaming Hive",
        "A swarm of black flies that consistently forms the shape of a human face with its mouth open. It makes no sound until someone listens closely. Researchers recognize the voice in their recordings, but each hears a different voice from everyone else.",
        100
    );

    // ========================================================
    //                      AX013
    // ========================================================

    anomalyCatalog.emplace_back(
        13,
        "The Faceless Watcher",
        "An enormous eye suspended from the security office ceiling by roots growing into the walls. Every facility monitor now displays the eye looking back. Security reports indicate that it sees everything, and increasingly seems to see events before they happen.",
        100
    );

    // ========================================================
    //                      AX014
    // ========================================================

    anomalyCatalog.emplace_back(
        14,
        "The Hungry Shadow",
        "A shadow on the wall of Corridor 5 with no person casting it. It reaches toward nearby objects and people, but its fingers initially pass through everything. Each night, its fingers become slightly more solid.",
        100
    );

    // ========================================================
    //                      AX015
    // ========================================================

    anomalyCatalog.emplace_back(
        15,
        "The Void Well",
        "A round, bottomless shaft in the floor of Sealed Room 8, chained shut from all four walls. It exhales darkness and carries whispers upward. The chains were installed after the first expedition and are bolted from inside the room.",
        100
    );

    // ========================================================
    //                      AX016
    // ========================================================

    anomalyCatalog.emplace_back(
        16,
        "The Unit & Its Supervisor",
        "A robot vacuum with a black cat riding on top. The vacuum deliberately spreads debris into patterns instead of cleaning. The cat determines its route, and researchers suspect the resulting debris trails are maps.",
        100
    );

    // ========================================================
    //                      AX017
    // ========================================================

    anomalyCatalog.emplace_back(
        17,
        "Hinders",
        "A former programming instructor carrying a whiteboard marker, haunted by students who preferred throwing code at problems without understanding them. He now throws it back. He can travel rapidly across affected surfaces. A whiteboard can pacify him, at which point he begins explaining. Researchers are advised to take notes.",
        100
    );

    // ========================================================
    //                      AX018
    // ========================================================

    anomalyCatalog.emplace_back(
        18,
        "The Spliced Drifter",
        "An entity that floats through corridors in disconnected pieces that do not quite align. People who pass through it emerge physically unharmed but temporally or sequentially displaced, experiencing memories from the future or delayed movements. It appears to be searching for a missing piece lost during a teleporter experiment.",
        100
    );

    // ========================================================
    //                      AX019
    // ========================================================

    anomalyCatalog.emplace_back(
        19,
        "The Memory Thief",
        "An entity that visits sleeping staff and extracts something from them using a thin white thread. Victims wake rested and pleasant but gradually lose pieces of their identity, beginning with birthdays and passwords and eventually forgetting their own names. Researchers suspect it is collecting pieces of a face of its own.",
        100
    );

    // ========================================================
    //                      AX020
    // ========================================================

    anomalyCatalog.emplace_back(
        20,
        "The Submerged",
        "An enormous presence beneath the flooded reservoir in Sublevel 3. Although the water is twelve feet deep, sonar indicates that the reservoir extends much farther down. Something enormous rests below the surface and rises slightly toward light. The water level increases by half an inch every week.",
        100
    );

    // ========================================================
    //                      AX021
    // ========================================================

    anomalyCatalog.emplace_back(
        21,
        "The Spider's Web",
        "A spider web stretches across the doorway of Store Room R-2, woven in the exact outline of a standing person. One small spider sits where the heart would be. Lab tests show that each strand is spun around a single human hair, and every hair belongs to a current staff member. When a strand snaps, its owner stumbles, loses their train of thought, and doesn't get it back. The spider has started cutting strands on purpose, slowly, one a day. It is working its way toward the heart.",
        100
    );

    // ========================================================
    //                      AX022
    // ========================================================

    anomalyCatalog.emplace_back(
        22,
        "The Surprise Box",
        "A wooden jack-in-the-box with a star on the front and a crank on the side. Staff hear its tune playing at night. The crank doesn't turn. The lid has been opened just a crack, and a clawed hand reaches out through it. Each night the tune plays a few notes further than the night before. It has never reached the end of the song.",
        100
    );

    // ========================================================
    //                      AX023
    // ========================================================

    anomalyCatalog.emplace_back(
        23,
        "The Nobody isn't It",
        "A girl stands in a corner with her hands over her eyes and counts out loud to ten. She is harmless. The tall thing that shows up in the nearest doorway while she counts is not. Containment staff have one job: never let her reach ten. She has started counting faster.",
        100
    );

    // ========================================================
    //                      AX024
    // ========================================================

    anomalyCatalog.emplace_back(
        24,
        "The Familiar Face",
        "A white porcelain mask with hollow eyes, a smile that's too wide and a crack on its left cheek. Anyone who wears it is recognized by everyone they meet as someone those people loved and lost. Wearers stop taking it off, and after the ninth day they no longer can. The crack appeared on the cheek of its most recent wearer first.",
        100
    );

    // ========================================================
    //                      AX025
    // ========================================================

    anomalyCatalog.emplace_back(
        25,
        "The Late Reflection",
        "An antique floor mirror that shows a woman in a long dress standing with her back to the room. No one stands in front of the mirror. Each night she takes one step deeper into the glass. Staff who check the mirror alone say that when she finally reaches the back wall, she'll have to turn around.",
        100
    );

    // ========================================================
    //                      AX026
    // ========================================================

    anomalyCatalog.emplace_back(
        26,
        "The Keymonger",
        "A crow whose whole body is made of old iron keys, with one more held in its beak. Every key on it has opened something in the facility. Whenever a key goes missing, a new feather grows. Last month it grew a key that fits the main containment vault. It hasn't used it yet. It has been seen near the door.",
        100
    );

    // ========================================================
    //                      AX027
    // ========================================================

    anomalyCatalog.emplace_back(
        27,
        "The Headcount",
        "A figure in a hazmat suit with a solid black visor walks the facility at shift change, taking a headcount on its clipboard. Its total is always one higher than the number of staff on site. It has never explained the extra name. Last Tuesday its count matched the roster exactly, and nobody on that shift has been able to sleep since.",
        100
    );

    // ========================================================
    //                      AX028
    // ========================================================

    anomalyCatalog.emplace_back(
        28,
        "The Turndown",
        "Bed 31 in the dormitory always has a shape under the blanket, lying on its back. When the blanket is pulled back, nobody is there, but the mattress stays pressed down and warm. Housekeeping remakes the bed every morning, and the shape is back by noon. Residents of Room 31 now sleep in the chair. The last person to sleep in the bed, in 2023, said someone shifted over to make room for him. The slippers beside the bed are his size. He left the facility that spring, and his family say he never came home.",
        100
    );

    // ========================================================
    //                      AX029
    // ========================================================

    anomalyCatalog.emplace_back(
        29,
        "The Neighbor",
        "It's only ever seen in open-plan offices, looking over cubicle walls on a neck far too long to fit behind them. It has never spoken or come any closer. Staff who look up from their desks find it already watching, and they say it has been watching for a long time. The cubicle it hangs over is always the one assigned to the next new hire.",
        100
    );

    // ========================================================
    //                      AX030
    // ========================================================

    anomalyCatalog.emplace_back(
        30,
        "The Loose Exchange",
        "A vending machine in the Sublevel 4 break room, stocked with human teeth, wristwatches and wedding rings. The coin slot is shaped like a mouth, and it won't take coins. Staff who are hungry enough to use it remember making a purchase, but not what they paid. Every ring in the machine has been claimed by a staff member who doesn't remember being married.",
        100
    );

    // ========================================================
    //                      AX031
    // ========================================================

    anomalyCatalog.emplace_back(
        31,
        "The Comfort Object",
        "A worn teddy bear with one missing eye and a zipper down its belly. Anyone who holds it sleeps deeply and without nightmares. In the morning, the teeth behind the zipper have one more row. Staff are not allowed to hold it. Staff keep asking to.",
        100
    );

    // ========================================================
    //                      AX032
    // ========================================================

    anomalyCatalog.emplace_back(
        32,
        "The Donated Organ",
        "A human heart floats in Specimen Jar SJ-0 in the Biology Archive. There is no donor record. It beats in exact time with the most recently hired staff member, and switches the moment a new hire badges in. On 2024-08-11 at 09:14 it stopped for 40 seconds. Every staff member was found alive, HR has no record of hiring anyone that morning, and the heart has kept the new rhythm ever since.",
        100
    );

    // ========================================================
    //                      AX033
    // ========================================================

    anomalyCatalog.emplace_back(
        33,
        "The Welcome Mat",
        "A plain door at the end of the Sublevel 6 corridor. It has no handle on this side, and nobody has ever opened it. The row of shoes outside it gets one pair longer whenever a staff member goes missing, and every pair is lined up neatly with the laces tied. This morning's pair was child-sized. The facility has no children on staff.",
        100
    );

    // ========================================================
    //                      AX034
    // ========================================================

    anomalyCatalog.emplace_back(
        34,
        "The Aviary",
        "An ornate birdcage with a researcher inside, sitting on the perch and hugging their knees. The door has been open for six years and they haven't left. Their staff file says they're still on active duty, still sending emails and still at their desk. Nobody wants to be the one who asks which of them is real.",
        100
    );

    // ========================================================
    //                      AX035
    // ========================================================

    anomalyCatalog.emplace_back(
        35,
        "The Intake Vent",
        "Whenever the corridor lights are off, a pair of eyes can be seen through a ventilation grate on Sublevel 4. The duct behind the grate was filled with concrete in 2011 and leads nowhere. For fourteen years every grate on the sublevel has breathed out together, once every six seconds, at body temperature. None of them ever breathed in. At 02:40 on 2026-10-30, every grate on the sublevel breathed in.",
        100
    );

    // ========================================================
    //                      AX036
    // ========================================================

    anomalyCatalog.emplace_back(
        36,
        "The Scale Model",
        "A dollhouse in Archive Room R-7 is an exact model of the facility, correct down to the redacted floors. It has one lit room. A small doll stands in it, and the doll always matches whoever is alone in that room in the real building. A tall, thin figure with no face stands beside it. Staff who have been in the lit room report nothing unusual. The model's figure gets one room closer to the small doll every day, and its arm is now raised. Earlier this week the dollhouse grew a sixth floor that isn't on any blueprint, and its lights are on.",
        100
    );

    // ========================================================
    //                      AX037
    // ========================================================

    anomalyCatalog.emplace_back(
        37,
        "The Door Ajar",
        "A door has appeared in the north wall of Corridor C-12, which was solid brick until 1999. It is always open exactly four centimetres. Nobody has ever seen it closed, and nobody has ever seen past the gap. On every inspection the fingers around its edge are a little longer and a little more numerous. The current count is nineteen, from knee height to the lintel. Personnel are instructed never to stand where the gap can see them. The door has started trying to open wider, very slowly, like someone being polite.",
        100
    );

    // ========================================================
    //                      AX038
    // ========================================================

    anomalyCatalog.emplace_back(
        38,
        "The Temper Tape",
        "A tape measure in the Facilities toolbox measures how much patience a person has left, in centimetres. Managers check it before giving bad news, and HR schedules hard conversations around it. The staff average is 140 cm on Monday and 12 cm by Friday afternoon. When it was pointed at the occupant of Containment Cell 9, it ran out 400 metres of tape. Then it curled into a question mark, because it doesn't know what that occupant is being patient for.",
        100
    );

    // ========================================================
    //                      AX039
    // ========================================================

    anomalyCatalog.emplace_back(
        39,
        "Moore",
        "A broad, bearded man in a dark work shirt with a blank name patch. He says he is not an anomaly. He says he is the building services supervisor. Records show no hire date, no supervisor and no office. When he finds a building code violation or unpermitted work, he roars, and the roar can be heard on every level of the facility at once, including sealed sublevels that have no ventilation. Containment cells report their occupants going quiet for hours afterward. Staff are advised to pull their permits. Moore is aware. Moore was always aware.",
        100
    );

    // ========================================================
    //                      AX040
    // ========================================================

    anomalyCatalog.emplace_back(
        40,
        "The Handler",
        "A wooden marionette in a plain grey suit hangs in Lost Property Room L-2. Its strings run up through the ceiling tiles and keep going past the floor above. No blade has ever cut them. Whenever the marionette moves, someone somewhere in the facility makes the same movement without noticing. Researchers have logged 1,204 matching movements, and affected staff wake up with thin red lines around their wrists. On 2026-11-25 the marionette's strings went slack and it dropped to the floor. Every staff member said they felt lighter afterward. The strings still hang there with nothing attached, and they are still moving.",
        100
    );

    // ========================================================
    //                      AX041
    // ========================================================

    anomalyCatalog.emplace_back(
        41,
        "The Water Cooler",
        "The bubbles in the Sublevel 1 water cooler gather into a pair of lips and gurgle out office gossip. The gossip is always true and almost always petty: who microwaved fish, who is dating whom in Accounting, who keeps \"forgetting\" their mug. HR officially treats it as a confidential informant. On 2026-10-31 it gurgled \"THEY ARE IN THE WALLS.\" After a long pause it added \"jk.\" It hasn't said \"jk\" since, and nobody has replaced the jug since 2021.",
        100
    );

    // ========================================================
    //                      AX042
    // ========================================================

    anomalyCatalog.emplace_back(
        42,
        "The Second Moon",
        "A cratered moon, 3 metres across, floats in Storage Room S-11. The room is 3.2 metres tall. Tides in the facility's water tanks follow it, and staff have felt a slight pull toward it at night. The craters on its surface form a face that looks like a skull, with its mouth open. The face is always turned toward the sleeping quarters. Every full cycle, the moon rises one more centimetre, and Facilities has stopped asking what it will do when it reaches the ceiling.",
        100
    );

    // ========================================================
    //                      AX043
    // ========================================================

    anomalyCatalog.emplace_back(
        43,
        "The Vestibule",
        "A seamless black monolith, 31 metres tall, stands in the Lower Atrium, which is only 9 metres high. Measurements show it isn't touching the ceiling. There's an ordinary wooden door at its base that opens onto a lit hallway no camera can see down. Fourteen staff have gone in to survey it, and all fourteen came back. Exit interviews describe the hallway as \"familiar\" and \"kind.\" Their families say the people who came back stand too close, never blink, and have learned their names.",
        100
    );

    // ========================================================
    //                      AX044
    // ========================================================

    anomalyCatalog.emplace_back(
        44,
        "The Innermost",
        "A set of nesting dolls was found on the desk of a researcher who had been reported missing that morning. Each time the set is opened it has one more doll. Every new doll's painted face looks like the researcher, a little more frightened each time, and the smallest ones aren't painted at all: they're bone. The set has been opened 31 times. The newest, smallest doll has a tiny staff badge carved into its chest. The name on the badge belongs to the person who opened it.",
        100
    );

    // ========================================================
    //                      AX045
    // ========================================================

    anomalyCatalog.emplace_back(
        45,
        "The Hazard Notice",
        "A traffic cone appears in facility corridors right in front of hazards before they happen. It has marked a wet floor ten minutes before the spill, a loose tile, and a door that was about to jam. Accidents are down 88%, and staff walk around it without asking why. Since Monday it has been standing in front of the door at the end of Corridor D-9, which leads to the staff dormitory. Nothing is wrong with the door, and nothing is wrong with the dormitory yet. Staff are sleeping at their desks while Facilities works out which side of the door the hazard is on.",
        100
    );

    // ========================================================
    //                      AX046
    // ========================================================

    anomalyCatalog.emplace_back(
        46,
        "The Dispensary",
        "A vending machine in the Sublevel 4 canteen gives each person exactly what they'll need in the next hour. Past items include a first-aid kit, a flashlight, tissues, a sandwich, a teddy bear, and one key that opened one door one time. It takes no money. Staff who use it report losing about 20 minutes of sleep that night. People who ignore what it gives them always regret it. On 2026-11-11 it gave Technician B. Ruiz a small shovel. Ruiz was fine, and spent the afternoon planting a garden. Since then it has handed out eleven more shovels to eleven other people, and nobody has asked what they're for.",
        100
    );

    // ========================================================
    //                      AX047
    // ========================================================

    anomalyCatalog.emplace_back(
        47,
        "The Last Call",
        "A horn loudspeaker is bolted to a concrete pillar in Stairwell S-4. Its cable has been cut and connects to nothing. It pages staff by full name: \"Paging [NAME] to the front desk.\" The facility has no front desk. Seven staff have answered and gone down the stairwell. Each came back up two hours later with no memory of where they'd been and a blank visitor sticker on their chest. At 04:12 this morning the speaker said: \"Paging all staff to the front desk. Your visitor has arrived.\"",
        100
    );

    // ========================================================
    //                      AX048
    // ========================================================

    anomalyCatalog.emplace_back(
        48,
        "The Motion to Adjourn",
        "When any meeting in Conference Room C-3 goes past 45 minutes, the swivel chair at the head of the table rolls out of the room at a steady walking pace. Anyone sitting in it is delivered, unharmed, to the break room. Meetings in C-3 are now 61% shorter, and staff book the room on purpose. Once, the chair left a meeting after four minutes. A review of the minutes found the meeting didn't need to happen.",
        100
    );

    // ========================================================
    //                      AX049
    // ========================================================

    anomalyCatalog.emplace_back(
        49,
        "The Deep Freeze",
        "A chained chest freezer in Kitchen Store K-2 has never been plugged in. It frosts over completely every night. X-ray shows one adult body frozen inside in a fetal position. Dental scans match it to Technician D. Holloway, who is alive, at work, and always cold. Each time the freezer is defrosted, Holloway's body temperature drops by one degree. New handprints appear in the frost every night, always from the outside. They're Holloway's, and he doesn't remember making them.",
        100
    );

    // ========================================================
    //                      AX050
    // ========================================================

    anomalyCatalog.emplace_back(
        50,
        "The Outline",
        "A human-shaped hole was found knocked through the north wall of Corridor C-4. The brick around it was broken from the inside, and the rubble lies on the corridor side. The hole has no back. Torchlight, probes and sound go in and never come back out. A figure made of the same darkness stands in it at all times, the exact size and shape of the nearest staff member, and it changes shape whenever someone new walks past. Last Monday it kept its shape after the staff member left. It is still holding that shape, and the staff member has not come back.",
        100
    );

    // ========================================================
    //                      AX051
    // ========================================================

    anomalyCatalog.emplace_back(
        51,
        "The Mooring",
        "A ship's anchor, barnacled and dripping, hangs just above the cracked floor of Sublevel 6 Storage B. The facility is 900 km from the nearest coast. Its chain runs up through a hole in the ceiling and keeps going past every floor above and out through the roof, where it vanishes into clear sky. The chain is under constant tension. Something up there is holding position over the facility. On 2026-11-21 the chain went slack for the first time and then pulled tight again, a few links shorter, as if whatever is up there is reeling itself in.",
        100
    );

    // ========================================================
    //                      AX052
    // ========================================================

    anomalyCatalog.emplace_back(
        52,
        "The Pupil",
        "A perfectly black sphere hangs in the centre of Observation Dome D-0. Light doesn't reflect off it, and instruments read it as a hole rather than an object. Ten researchers in lab coats orbit it in silence, one full rotation every 31 hours. They have been missing since the dome was opened in 1994. They haven't aged, and their eyes are open. In 2026 an eleventh figure joined the orbit. It is wearing a visitor badge with today's date, and every security log says nobody has entered the dome today.",
        100
    );

    // ========================================================
    //                      AX053
    // ========================================================

    anomalyCatalog.emplace_back(
        53,
        "The Attendant",
        "A tall, thin, faceless figure. It stoops through doorways it shouldn't fit through and is only ever recorded indirectly: in models, in photographs, and in reflections. Documented sightings and observations have found that it has never once approached a staff member. It has only been getting into position. Last night it appeared standing just inside the main entrance, waiting to be signed in.",
        100
    );

    // ========================================================
    //                      AX054
    // ========================================================

    anomalyCatalog.emplace_back(
        54,
        "The Absolution",
        "A wooden confessional booth stands in the decommissioned chapel on Sublevel 2. The chapel never had a priest. Staff who kneel at the lattice hear a soft voice from the other side asking them to confess, and they find themselves confessing things they haven't done yet. Every confession has later come true, word for word. Last week a guard knelt and said nothing at all. The voice thanked him for his honesty and told him he was forgiven in advance.",
        100
    );

    // ========================================================
    //                      AX055
    // ========================================================

    anomalyCatalog.emplace_back(
        55,
        "The Saddled",
        "The skeleton of a horse stands in Stall 4 of the old motor-pool stables. It's fully saddled and bridled, and nothing holds the bones together. It has been waiting since 1962 without moving, and the saddle is always warm. Veterinary staff confirm the stirrups have been let out over the years, one notch at a time, to fit someone taller. Last week the stirrups were adjusted again. They now match the inseam of the current Director exactly.",
        100
    );

    // ========================================================
    //                      AX056
    // ========================================================

    anomalyCatalog.emplace_back(
        56,
        "The Water Damage",
        "A stain in the shape of a person lying face down with arms outstretched has spread across the ceiling tiles of Corridor B-8. The floor above it is the roof. The stain drips steadily, and the water is body temperature and slightly salty, like tears. Facilities has replaced the tiles 30 times, and the stain comes back within a day. It is in a slightly different position each time, as if whoever is up there is crawling toward the stairwell.",
        100
    );

    // ========================================================
    //                      AX057
    // ========================================================

    anomalyCatalog.emplace_back(
        57,
        "The Safety Mascot",
        "The facility's safety mascot costume was retired in 1988, after the employee wearing it during Safety Week sat down in Store Room S-3 and didn't get up. The costume sits in the same folding chair today. When it's unzipped, it's empty. When it's zipped up, two human eyes look out of the mouth hole and blink. The mascot shows up in the background of every safety training video filmed since 1988, a little closer to the camera each time. The headcount at last week's fire drill came out one too many, and the chair in S-3 was empty.",
        100
    );

    // ========================================================
    //                      AX058
    // ========================================================

    anomalyCatalog.emplace_back(
        58,
        "The Reflected Door",
        "Dormitory Room 22 has one door, and it's in front of the standing mirror. In the mirror there's a second door behind whoever is looking. It's open, and a dark figure stands in it with its head tilted, listening. When residents turn around, they see a bare wall. The figure in the reflection has moved one step into the room every night. Last night the resident stood at the mirror and saw the figure inside the room, and their own bed behind it with someone asleep in it.",
        100
    );

    // ========================================================
    //                      AX059
    // ========================================================

    anomalyCatalog.emplace_back(
        59,
        "The Choir of Glass",
        "A formation of crystalline figures that transmit synchronized thoughts despite possessing no detectable intelligence.",
        100
    );

    // ========================================================
    //                      AX060
    // ========================================================

    anomalyCatalog.emplace_back(
        60,
        "The Front Row",
        "A seated figure has been at every all-hands meeting held in Assembly Hall A since 1962. It's always first to arrive, always in the front row, and always facing the empty podium. Cameras lose it the moment the meeting begins, but staff in the second row feel slow breathing on their knees. It has never missed a meeting. On 2026-11-27, with nothing booked, the podium microphone switched on by itself, and the figure stood up for the first time.",
        100
    );

    // ========================================================
    //                      AX061
    // ========================================================

    anomalyCatalog.emplace_back(
        61,
        "The Night Shift",
        "A battered mop bucket moves through empty corridors after hours, leaving freshly cleaned floors and wet footprints that terminate at solid walls. No cleaner has ever been observed. Each morning the footprints end a little closer to the staff quarters.",
        100
    );

    // ========================================================
    //                      AX062
    // ========================================================

    anomalyCatalog.emplace_back(
        62,
        "The Suggestion Box",
        "A wooden suggestion box with a single eye visible through its slot. Every submitted suggestion is carried out literally, regardless of feasibility. Four unidentified employees stand behind it, waiting for their next assignment.",
        100
    );

    // ========================================================
    //                      AX063
    // ========================================================

    anomalyCatalog.emplace_back(
        63,
        "The Exit Sign",
        "An illuminated exit sign points toward a door absent from every facility blueprint. Footprints leading through the doorway never return. The running figure on the sign occasionally turns toward approaching personnel.",
        100
    );

    // ========================================================
    //                      AX064
    // ========================================================

    anomalyCatalog.emplace_back(
        64,
        "The Unfinished Saint",
        "A suspended porcelain figure surrounded by disconnected geometric halos. Its appearance changes whenever the facility loses power.",
        100
    );

    // ========================================================
    //                      AX065
    // ========================================================

    anomalyCatalog.emplace_back(
        65,
        "The Spare Suit",
        "An unissued hazmat suit hangs between two ordinary protective suits. Its interior remains warm, and its visor fogs at a steady breathing rate despite being empty. A handprint periodically appears on the inside of the visor.",
        100
    );

    // ========================================================
    //                      AX066
    // ========================================================

    anomalyCatalog.emplace_back(
        66,
        "The Lot Keeper",
        "A tall figure with antlers made of bare branches, standing under the light pole in the far corner of the staff parking lot. Each night it stands one row closer to the building. Security footage shows it was in Row 14 at the start of the month. There are 15 rows.",
        100
    );

    // ========================================================
    //                      AX067
    // ========================================================

    anomalyCatalog.emplace_back(
        67,
        "The Lost Commute",
        "A bus that isn't on any route stops at an empty rural shelter at 3:17 a.m. There's no driver. Every window is full of passengers, and all of them are looking at the bench. The facility is printed on its route map.",
        100
    );

    // ========================================================
    //                      AX068
    // ========================================================

    anomalyCatalog.emplace_back(
        68,
        "The Nepotist",
        "Researchers believe it is related directly to the New Hire [AX007]. It is slightly smaller in stature than AX007, but has the same mannerisms and baseline behavior. It also has a clipboard. The mask it wears is of noticeably poorer quality as well. It is as if a child rushed through a task. It giggles at the most inappropriate moments as it shadows employees around the facility.",
        100
    );

    // ========================================================
    //                      AX069
    // ========================================================

    anomalyCatalog.emplace_back(
        69,
        "The Stairwell Dweller",
        "A long-limbed figure climbs the sublevel stairwell from railing to railing. It is always one floor below whoever is looking down, regardless of their position. Staff take the elevator now.",
        100
    );

    // ========================================================
    //                      AX070
    // ========================================================

    anomalyCatalog.emplace_back(
        70,
        "The Future Shadow",
        "A freestanding silhouette that mimics personnel who have never entered the facility. Its movements occasionally precede their arrival.",
        100
    );

    // ========================================================
    //                      AX071
    // ========================================================

    anomalyCatalog.emplace_back(
        71,
        "The Honeycomb",
        "A man in a shirt and tie. His face is wax comb, and each cell holds an eye. The empty cells are filling.",
        100
    );

    // ========================================================
    //                      AX072
    // ========================================================

    anomalyCatalog.emplace_back(
        72,
        "The Hand Tree",
        "A dead tree on the hill past the perimeter fence, and every branch ends in a hand. The hands wave at the night patrol. Last week one of them was wearing a facility wedding band.",
        100
    );

    // ========================================================
    //                      AX073
    // ========================================================

    anomalyCatalog.emplace_back(
        73,
        "The Hourglass Worm",
        "A segmented worm composed of linked hourglasses, with a circular mouth lined with teeth. Clocks run backward wherever it passes. Sand in its hourglasses rises rather than falls, and each newly formed segment bears tomorrow's date.",
        100
    );

    // ========================================================
    //                      AX074
    // ========================================================

    anomalyCatalog.emplace_back(
        74,
        "The Pacer",
        "On Route 9, something runs beside your car on all fours at any speed. It looks in the window and smiles. It is waiting for you to stop.",
        100
    );

    // ========================================================
    //                      AX075
    // ========================================================

    anomalyCatalog.emplace_back(
        75,
        "The Jointed Man",
        "An elongated humanoid with unusually articulated limbs steps over the power lines on Route 9 when the fog is down. Drivers who stop to look are not in their cars afterward. Their headlights are always left on.",
        100
    );

    // ========================================================
    //                      AX076
    // ========================================================

    anomalyCatalog.emplace_back(
        76,
        "The Burn Notice",
        "An unplugged chrome toaster in the Sublevel 1 kitchenette toasts anything put into it, including paperwork and one stapler. Every slice comes out with a single burned mark rating the user's day so far: a star, a smiley face, a flat line or a frown. Staff surveys put its accuracy at 98%. On bad days it toasts a second slice nobody asked for. On 2026-11-02 Dr. L. Brandt got a star. He hadn't told anyone that his daughter was born that morning.",
        100
    );

    // ========================================================
    //                      AX077
    // ========================================================

    anomalyCatalog.emplace_back(
        77,
        "The Rubber Debugging Duck",
        "A small yellow rubber duck sits beside an unused programming terminal. When staff explain a software error to it, the error corrects itself without any recorded code changes. Recently, the duck has begun identifying errors in programs that have not yet been written. Its reflection occasionally opens its beak.",
        100
    );

    // ========================================================
    //                      AX078
    // ========================================================

    anomalyCatalog.emplace_back(
        78,
        "The Sleepwalkers",
        "Staff on-site walk into the reservoir in their sleep, single file. One of them always looks back.",
        100
    );

    // ========================================================
    //                      AX079
    // ========================================================

    anomalyCatalog.emplace_back(
        79,
        "The Isolation Tent",
        "A plastic quarantine tent stands in Infirmary Isolation Bay 2, and a tall silhouette with coarse hair and too many arms always presses against it from inside. When the tent is unzipped, there's only an empty cot. Every patient treated in Bay 2 since 1981 has recovered completely within hours. Each one goes home with one arm that feels like it belongs to someone else. After every recovery, the silhouette has one more arm. It now has eight, and the infirmary admitted eleven patients this week.",
        100
    );

    // ========================================================
    //                      AX080
    // ========================================================

    anomalyCatalog.emplace_back(
        80,
        "The Hunting Trophy",
        "A hunting trophy has hung in the Officers' Lounge since 1962. It's a mounted antlered head with a calm human face and closed eyes, as if it's asleep. Its antlers grow one new point every year. Staff working late hear it breathing, and sometimes it murmurs staff names in the slow, fond voice of someone remembering a good season. The brass plate under it was blank until last month, when an engraving appeared overnight. It's a date: the opening day of next autumn's hunting season.",
        100
    );

    // ========================================================
    //                      AX081
    // ========================================================

    anomalyCatalog.emplace_back(
        81,
        "The Skeletal Key",
        "The night janitor's key ring holds 212 keys, and each one opens a door in the facility. The 213th key is a human finger bone with teeth cut into its tip. It doesn't fit any lock on site. X-rays confirm the bone is real, and DNA matches the night janitor, who still has all ten fingers. Each month the bone key is a little longer, as if it's still growing. On Wednesday the janitor found a new keyhole on Sublevel 6, cut into a bare concrete wall where there is no door. The keyhole is the shape of a knuckle, and nobody has tried the key.",
        100
    );

    // ========================================================
    //                      AX082
    // ========================================================

    anomalyCatalog.emplace_back(
        82,
        "The Unassigned Locker",
        "Changing Room C-2 has five lockers, but its inventory lists four. The middle locker isn't on any floor plan and is always open about four centimetres. A face pressed upright inside watches through the gap. Each person who looks into the gap sees their own face, eyes open, standing very still. Padlocks on the lockers on either side reset overnight to the birth date of whoever looked in last. Since Monday the gap has been getting narrower. Records thinks that when it closes, the locker will finally have an owner.",
        100
    );

    // ========================================================
    //                      AX083
    // ========================================================

    anomalyCatalog.emplace_back(
        83,
        "The Air Return",
        "The return-air vent in Dormitory Corridor D-2 has pale fingers curled through its slats at all times. In 1979 surveyors counted 23 fingers. Today there are 61, from hands at different heights. Duct maps show the vent connects to every bedroom in the dormitory. At night the airflow reverses, and residents wake up feeling as if someone is breathing slowly onto them. Facilities welded a steel plate over the grate, and the fingers came through the plate. Last week a resident counted the fingers and found one wearing her wedding ring. She was still wearing her own.",
        100
    );

    // ========================================================
    //                      AX084
    // ========================================================

    anomalyCatalog.emplace_back(
        84,
        "The Bait Hook",
        "A fishing line hangs out of the ceiling above the long table in Conference Room 4. There's no hole in the ceiling tiles. A barbed hook hangs at head height, baited with a staff ID badge, and the badge changes every week. Nobody has bitten. Last Tuesday the line was reeled up a metre during a budget meeting, and the badge was the one the Director had worn that morning. He's still wearing his.",
        100
    );

    // ========================================================
    //                      AX085
    // ========================================================

    anomalyCatalog.emplace_back(
        85,
        "The ID Orchard",
        "A dead tree grows through the cracked tiles of the sealed Atrium Garden. It has never had leaves. A new staff ID badge appears on its branches whenever someone is hired. The badges look identical to the real ones, but they're warm. As the months go by, each one hangs a little lower, and when a badge drops, its owner leaves the facility within a week. Groundskeepers have tried to prop branches up, and the badges drop anyway. This season the whole tree is heavy, and the lowest branch is almost touching the floor.",
        100
    );

    // ========================================================
    //                      AX086
    // ========================================================

    anomalyCatalog.emplace_back(
        86,
        "The Access Hatch",
        "Every ceiling hatch in the dormitory wing was screwed shut in 1985. The hatch above Corridor D-7 opens by itself anyway, and a long-haired figure with large dark eyes looks down through it, gripping the edges. It doesn't come down. It watches and it learns. Residents report hearing their own voices in the ceiling at night, repeating things they said at dinner. Last week the voice in the ceiling said something no resident had said yet. The next morning a resident said it, word for word, and had no idea why.",
        100
    );

    // ========================================================
    //                      AX087
    // ========================================================

    anomalyCatalog.emplace_back(
        87,
        "The Sinew",
        "A suspended, fibrous mass hangs from the ceiling of Lab 7, pulled tight by strands anchored into every corner. It pulses like it's under strain. Something inside is growing, and the strands get tighter every day. Nobody knows what happens when one snaps. The overturned stool below it belonged to the last person who tried to take a sample.",
        100
    );

    // ========================================================
    //                      AX088
    // ========================================================

    anomalyCatalog.emplace_back(
        88,
        "The Unfinished Man",
        "It walks the halls exactly like Officer Danes did: same stride, same stop at the water fountain. It's half finished. One side wears his uniform and the other side is still rough. Each week it copies a little more of him. Officer Danes has started calling in sick, and nobody has checked which one of them is calling.",
        100
    );

    // ========================================================
    //                      AX089
    // ========================================================

    anomalyCatalog.emplace_back(
        89,
        "The Tenant Upstairs",
        "A figure standing in an empty room, with its neck stretching up through a hole in the ceiling. Its head isn't at the end of the neck. It looks down through a different crack in the corner. The floor above is a storage closet, and the closet is locked from the inside.",
        100
    );

    // ========================================================
    //                      AX090
    // ========================================================

    anomalyCatalog.emplace_back(
        90,
        "The Breaker",
        "A spindly creature that lives inside the main electrical panel and feeds on the current. Each time it eats, it causes a brownout somewhere in the facility. It always picks the containment cell with the most dangerous occupant. Replacement breakers are found chewed by morning.",
        100
    );

    // ========================================================
    //                      AX091
    // ========================================================

    anomalyCatalog.emplace_back(
        91,
        "The Dinner Guest",
        "A gaunt humanoid sits at the head of the cafeteria table on the night shift, jaw open and silverware in hand, perfectly polite. It doesn't eat food. Each night one chair at the table is pulled out a little further. Policy: never sit down. Never say you're hungry.",
        100
    );

    // ========================================================
    //                      AX092
    // ========================================================

    anomalyCatalog.emplace_back(
        92,
        "The Static Congregation",
        "Every security monitor in the facility shows the same grinning face. The cameras still work, but they no longer show what's in front of them. They show what's coming. The center monitor in Security Office B broke last Tuesday, and something reached through it.",
        100
    );

    // ========================================================
    //                      AX093
    // ========================================================

    anomalyCatalog.emplace_back(
        93,
        "The Gestalt",
        "It stays under the one working light in Storage Hall 3. Every face in it belongs to someone reported missing, and so does every arm, including the one still holding a blank ID badge. It reaches toward anyone who comes into the light. Researchers believe it isn't attacking. It's asking for help, and the help it wants is company.",
        100
    );

    // ========================================================
    //                      AX094
    // ========================================================

    anomalyCatalog.emplace_back(
        94,
        "The Sorry Void",
        "A small black hole with very large eyes. It once ate Sublevel 2. Since then it brings wilted flowers to the containment office every morning. Sublevel 2 has not been returned. The apology has been accepted anyway.",
        100
    );

    // ========================================================
    //                      AX095
    // ========================================================

    anomalyCatalog.emplace_back(
        95,
        "The Recursion Hall",
        "A corridor that repeats forever, with the same figure standing in every doorway. Walking toward it gets you nowhere. Walking away doesn't work either. Each time the hall is observed, the nearest figure is one doorway closer.",
        100
    );

    // ========================================================
    //                      AX096
    // ========================================================

    anomalyCatalog.emplace_back(
        96,
        "The Recirculation",
        "A skull-shaped smoke mass living in the HVAC system. It spreads from one vent to the next and replaces the facility air with something that only smells like air. Staff on affected levels report the same nightmare. The ventilation logs show the system breathing in when it should breathe out.",
        100
    );

    // ========================================================
    //                      AX097
    // ========================================================

    anomalyCatalog.emplace_back(
        97,
        "The Nighttime Visitor",
        "A skeletal figure with a wide, toothy grin that presses its hands against a window in the residential wing. That window is on the fourth floor, and it looks out onto solid concrete. It shows up on any window that someone has looked through after midnight. It is always smiling, and it always knows your name.",
        100
    );

    // ========================================================
    //                      AX098
    // ========================================================

    anomalyCatalog.emplace_back(
        98,
        "The Counting Hands",
        "A headless crouching body with dozens of arms, each hand holding up a different number of fingers. The numbers change once a day. Nobody knows what it's counting down to, but the totals are getting smaller.",
        100
    );

    // ========================================================
    //                      AX099
    // ========================================================

    anomalyCatalog.emplace_back(
        99,
        "The Null Shepherd",
        "A towering antlered figure with a staff and a line of kneeling followers behind it. The followers are former D-class personnel. They don't remember joining, and they don't stand up.",
        100
    );

    // ========================================================
    //                      AX100
    // ========================================================

    anomalyCatalog.emplace_back(
        100,
        "The Stitched Sun",
        "A black sun that shows up in the sky only inside the containment wing. Its mouth has been sewn shut, and the stitches are loosening. Facility policy: count the stitches every morning and report any change right away.",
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
