/*
Build a simple UPES Bidholi campus navigator. Let the user choose a start
and destination, then print the walking path and directions using the
landmarks and routes provided on the annotated campus map.
*/
#include <stdio.h>
enum Place {
    GATE, ENROL, MAC, HUBBLE, FOOD, UPPER, CONTAINERS, SITTING, LIBRARY,
    IT, CHOWK, B6, B7, B8, CAFE, BACK_GATE, SPORTS_STAIRS, LOWER_COURT,
    VOLLEY, CRICKET, ORANGE, UPPER_COURT, GROUND, GIRLS, MDC, JET, TULIP,
    HOSTEL_TURN, BOYS, LAB, MEDICAL, B10, RIGHT_TURN, AUD, B9, B34, FRISCO,
    CHAI, B5, B2, B1, MDC_TURN, BOTTOM9, BOTTOM10, SLOPE_JOIN, HUBBLE_EXIT, CHAI_TURN, BLOCK_JUNCTION, B5_REAR, B4, COUNT
};
const char *name[] = {
    "Main Gate", "Enrollment Office", "MAC", "Hubble", "Food Court",
    "Upper Path Turn", "Containers", "Sitting Area", "Library",
    "IT Department", "Gandhi Chowk", "Block 6", "Block 7", "Block 8",
    "Small Cafeteria", "Lower Sports Back Gate", "Sports Stair Gate",
    "Lower Basketball Court", "Volleyball Court", "Cricket Ground",
    "Team Orange", "Upper Basketball Court", "Ground", "Girls' Hostel",
    "MDC Guest House", "Fighter Jet", "Tulip", "Hostel and Lab Junction",
    "Boys' Hostel", "Laboratory Block", "Medical Block (Block 11)",
    "Block 10", "Right Road Junction", "Open Auditorium", "Block 9",
    "Block 3", "Frisco", "Chai Garam", "Block 5", "Block 2", "Block 1",
    "Girls' Hostel Turn", "Block 9 Turn (Bottom Road)",
    "Block 10 Turn (Bottom Road)", "Laboratory Slope Junction", "Hubble Exit Gate",
    "Chai Garam Turn", "Blocks 2, 5 and 10 Junction", "Road Behind Block 5", "Block 4"
};
enum Road { MAIN, BACK, FOOD_LINK, SPORTS_LINK, CHAI_LINK };
struct Path { int from, to; const char *out, *back; int road; };
const struct Path paths[] = {
    {GATE, ENROL, "From Main Gate, turn left and continue straight to the Enrollment Office.", "Follow the road past the Enrollment Office to Main Gate.", MAIN},
    {ENROL, MAC, "Keep straight from the Enrollment Office to MAC.", "Follow the road from MAC back toward the Enrollment Office.", MAIN},
    {MAC, UPPER, "Take the upper-right path from MAC toward Gandhi Chowk.", "At the junction, turn right toward MAC.", MAIN},
    {UPPER, CONTAINERS, "Take the first left to the Containers.", "Go straight from the Containers to the junction.", MAIN},
    {UPPER, SITTING, "Stay on the main road past the separate turn for Containers. The Sitting Area has its own junction.", "Go back along the main path to the Containers turn.", MAIN},
    {SITTING, LIBRARY, "At the Sitting Area, take the branch to the Library.", "Return to the Sitting Area junction.", MAIN},
    {SITTING, IT, "At the Sitting Area, take the branch to the IT Department.", "Return to the Sitting Area junction.", MAIN},
    {SITTING, CHOWK, "Stay on the main path and continue straight to Gandhi Chowk.", "Take the main path toward MAC until you reach the Sitting Area junction.", MAIN},
    {IT, B6, "Take the passage between the Library and IT Department toward Block 6.", NULL, BACK},
    {CHOWK, B8, "Take the leftmost road from Gandhi Chowk toward Block 8.", "Exit Block 8 straight onto the leftmost road and follow it back to Gandhi Chowk.", MAIN},
    {B8, B7, "Follow the road beside the blocks toward Block 7.", NULL, MAIN},
    {B7, B6, "Continue along the blocks toward Block 6.", NULL, MAIN},
    {CONTAINERS, B6, "Take the small staircase at the far right of the Containers to the rear path for Blocks 6, 7 and 8.", "Use the small staircase from the rear block path back to the Containers.", BACK},
    {B7, UPPER, "Use the connecting path back to the main road near the Containers.", NULL, BACK},
    {B8, UPPER, "Use the connecting path back to the main road near the Containers.", NULL, BACK},
    {CONTAINERS, BACK_GATE, "From the Containers, follow the backside path toward the lower sports gate.", NULL, BACK},
    {B8, BACK_GATE, "Follow the back road straight to the small gate on the right.", NULL, BACK},
    {BACK_GATE, LOWER_COURT, "Go through the small gate to the lower basketball court.", NULL, BACK},
    {B8, CAFE, "From Block 8, exit straight onto the leftmost road and head away from Gandhi Chowk toward the small cafeteria.", "Follow the main road toward Block 8.", MAIN},
    {CAFE, SPORTS_STAIRS, "Continue along the main road past the cafeteria until you see the sports stair gate.", NULL, MAIN},
    {SPORTS_STAIRS, LOWER_COURT, "Take the stairs down to the lower basketball court.", "Go up the stairs to the sports stair gate.", SPORTS_LINK},
    {LOWER_COURT, VOLLEY, "Continue within the lower sports area to the volleyball court.", NULL, MAIN},
    {LOWER_COURT, CRICKET, "Continue within the lower sports area to the cricket ground.", NULL, MAIN},
    {SPORTS_STAIRS, ORANGE, "Keep going straight on the road past the stair gate to Team Orange.", NULL, MAIN},
    {ORANGE, GROUND, "At the L-shaped Team Orange building, turn right and keep straight to the Ground.", NULL, MAIN},
    {ORANGE, UPPER_COURT, "Continue along the main road toward MDC and take the next left for the upper basketball court.", "Return to the main road and head toward Team Orange.", MAIN},
    {UPPER_COURT, GROUND, "Continue straight on the upper basketball route to the same Ground.", NULL, MAIN},
    {GROUND, GIRLS, "From the Ground, turn back and follow the path straight to the Girls' Hostel.", NULL, BACK},
    {ORANGE, MDC_TURN, "Stay on the leftmost road past Team Orange until you reach the right turn before MDC Guest House.", NULL, MAIN},
    {MDC_TURN, GIRLS, "Turn right before MDC Guest House and follow the road to the Girls' Hostel.", "Follow the hostel road back to the main road.", MAIN},
    {MDC_TURN, MDC, "Stay straight on the main road to the end for MDC Guest House.", "Head back along the main road to the Girls' Hostel turn.", MAIN},
    {CHOWK, JET, "Take the road alongside the Fighter Jet next to Gandhi Chowk.", NULL, MAIN},
    {JET, TULIP, "Keep straight on the Fighter Jet road to Tulip.", "Head back along the Fighter Jet road toward Gandhi Chowk.", MAIN},
    {TULIP, HOSTEL_TURN, "Continue straight past Tulip to the junction for the hostel and lab.", NULL, MAIN},
    {HOSTEL_TURN, BOYS, "Facing the Laboratory Block, the Boys' Hostel is on the left.", NULL, MAIN},
    {HOSTEL_TURN, LAB, "Continue straight ahead to the Laboratory Block.", NULL, MAIN},
    {CHOWK, RIGHT_TURN, "Take the rightmost road from Gandhi Chowk.", "Follow the main road back to Gandhi Chowk.", MAIN},
    {RIGHT_TURN, AUD, "Take the left turn toward the Open Auditorium.", NULL, MAIN},
    {AUD, B9, "Continue straight from the Open Auditorium to Block 9.", NULL, MAIN},
    {B9, B10, "Use the back stairs at the end of Block 9 to reach the Block 10 lane.", "Use the back stairs from the Block 10 lane to Block 9.", BACK},
    {RIGHT_TURN, B34, "At the junction, take the branch for Blocks 3 and 4 and follow it to Block 3.", "Go back to the junction by the Open Auditorium turn.", MAIN},
    {RIGHT_TURN, B4, "At the junction, take the branch for Blocks 3 and 4 and follow it to Block 4.", "Go back to the junction where the path splits toward the Open Auditorium.", MAIN},
    {B34, FRISCO, "Continue from Block 3 and take the next right to Frisco.", NULL, MAIN},
    {FRISCO, CHAI, "Continue straight from Frisco to Chai Garam.", NULL, MAIN},
    {RIGHT_TURN, B5, "Keep straight and take the small stair passage on the right to Block 5.", "Take the stair passage back to the main road.", MAIN},
    {CHAI, B34, "Facing Chai Garam, turn right toward Block 3 and the small connecting road.", NULL, MAIN},
    {B34, B2, "Follow the small road from Block 3 to Block 2.", NULL, BACK},
    {B2, B1, "Continue along the connecting road from Block 2 to Block 1.", NULL, MAIN},
    {GATE, HUBBLE, "Go straight from Main Gate and take the left turn before the Food Court turn.", NULL, MAIN},
    {GATE, FOOD, "Go straight from Main Gate. Pass the first left for Hubble, then take the next left to the Food Court.", "Head back along the main road toward Main Gate, past the Hubble turn.", MAIN},
    {HUBBLE, B2, "Use the connection from Hubble toward Block 2.", NULL, BACK},
    {FOOD, B5_REAR, "Take the path behind the Food Court to the road behind Block 5.", "Follow the path from the rear road to the Food Court.", FOOD_LINK},
    {B5_REAR, RIGHT_TURN, "Rejoin the main road by Block 5 and head back toward Gandhi Chowk.", "Follow the road toward Block 5 and rejoin the road behind it.", MAIN},
    {B5_REAR, B5, "Use the passage from the rear road to Block 5.", "Go back to the road behind Block 5.", BACK},
    {CHOWK, BOTTOM9, "Take the straight bottom road from Gandhi Chowk to the Block 9 turn.", "Stay on the bottom road all the way to Gandhi Chowk.", MAIN},
    {BOTTOM9, BOTTOM10, "Stay on the bottom road past the Block 9 turn to the Block 10 turn.", "Continue on the bottom road back toward the Block 9 turn.", MAIN},
    {BOTTOM9, B9, "Take the Block 9 turn off the bottom road.", "Return to the bottom road.", MAIN},
    {BOTTOM10, B10, "Take the Block 10 turn off the bottom road.", "Return to the bottom road.", MAIN},
    {BOTTOM10, MEDICAL, "Continue on the bottom road past the Block 10 turn to Block 11.", "Follow the bottom road back toward the Block 10 turn.", MAIN},
    {MEDICAL, SLOPE_JOIN, "Follow the bottom road to the Laboratory slope junction.", "Follow the bottom road toward Medical Block (Block 11).", MAIN},
    {LAB, SLOPE_JOIN, "Take the slope down from the Laboratory to the bottom road.", "Take the slope up toward the Laboratory Block.", MAIN},
    {CONTAINERS, LOWER_COURT, "Follow the curved road straight from the Containers to the lower basketball court.", "Follow the curved road straight from the lower court to the Containers.", MAIN},
    {HUBBLE, HUBBLE_EXIT, "Enter Hubble, go straight past reception, take a left, and keep straight until you exit the gate.", "Go through the gate into Hubble and head back past reception.", MAIN},
    {HUBBLE_EXIT, B1, "After exiting, ignore the stairs and keep straight on the road to Block 1.", "Follow the road back toward the Hubble exit gate without taking the stairs.", MAIN},
    {HUBBLE_EXIT, CHAI_TURN, "Continue straight on the road until the junction before the Food Court.", "Head back toward the Hubble exit gate.", MAIN},
    {CHAI_TURN, FOOD, "Take the side path that leads straight to the Food Court.", "Take the side path back toward the Hubble road.", FOOD_LINK},
    {CHAI_TURN, CHAI, "At the junction before the Food Court, turn left and go straight to Chai Garam.", "Return along the same path to the Hubble and Food Court junction.", CHAI_LINK},
    {CHAI, BLOCK_JUNCTION, "Continue from Chai Garam to the junction connecting Blocks 2, 5 and 10.", "Follow the connecting path back toward Chai Garam.", MAIN},
    {BLOCK_JUNCTION, B2, "From the junction, follow the path for Block 2.", "Return to the junction from Block 2.", CHAI_LINK},
    {BLOCK_JUNCTION, B5, "From the junction, follow the path for Block 5.", "Return to the junction from Block 5.", CHAI_LINK},
    {BLOCK_JUNCTION, B10, "From the junction, follow the path for Block 10.", "Return to the junction from Block 10.", CHAI_LINK},
};
int get_place(const char *prompt)
{
    int n, ch, valid;
    for (;;) 
    {
        printf("%s", prompt);
        valid = scanf("%6d", &n);
        if (valid == EOF) return -1;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t' && ch != '\r') valid = 0;
        }
        if (valid == 1 && n >= 0 && n <= COUNT) return n - 1;
        printf("Enter a number from 1 to %d, or 0 to exit.\n", COUNT);
    }
}
int find_path(int start, int end, int shortcuts, int parent[], int link[])
{
    int queue[COUNT], head = 0, tail = 0, i, at, next, from, to;

    int hubble_food = (start == HUBBLE && end == FOOD) ||
                      (start == FOOD && end == HUBBLE);

    for (i = 0; i < COUNT; i++) parent[i] = -1;
    parent[start] = start;
    queue[tail++] = start;

    while (head < tail && parent[end] == -1) {
        at = queue[head++];
        for (i = 0; i < (int)(sizeof paths / sizeof paths[0]); i++) {
            int road = paths[i].road;
            if (!shortcuts && road != MAIN &&
                !(road == FOOD_LINK && (start == FOOD || end == FOOD)) &&
                !(road == SPORTS_LINK && (start == UPPER_COURT || end == UPPER_COURT)) &&
                !(road == CHAI_LINK && (start == CHAI || end == CHAI ||
                  start == BLOCK_JUNCTION || end == BLOCK_JUNCTION))) continue;
            from = paths[i].from;
            to = paths[i].to;
            if (!shortcuts && hubble_food && from == GATE) continue;
            next = from == at ? to : to == at ? from : -1;
            if (next != -1 && parent[next] == -1) {
                parent[next] = at;
                link[next] = i;
                queue[tail++] = next;
            }
        }
    }
    return parent[end] != -1;
}
void show_route(int start, int end)
{
    int parent[COUNT], link[COUNT], route[COUNT], count = 0, i, at;
    int main_path = find_path(start, end, 0, parent, link);

    if (!main_path && !find_path(start, end, 1, parent, link)) {
        printf("\nNo mapped path found.\n");
        return;
    }
    for (at = end; at != start; at = parent[at]) route[count++] = at;
    printf("\n============================================================\n");
    printf(" WALKING PATH  |  %s to %s\n", name[start], name[end]);
    if (start != end) printf(" %s\n", main_path ? "Main roads and marked paths" : "Includes a back path or shortcut");
    printf("============================================================\n");
    printf(" %s", name[start]);
    for (i = count - 1; i >= 0; i--) printf(" -> %s", name[route[i]]);
    printf("\n");
    if (count == 0) printf("\n You're already at your destination.\n");
    for (i = count - 1; i >= 0; i--) {
        at = route[i];
        const struct Path *p = &paths[link[at]];
        const char *step = p->to == at ? p->out : p->back;
        printf("\n %02d  %s\n     ", count - i, name[at]);
        if (step) printf("%s\n", step);
        else printf("Follow the connecting path toward %s.\n", name[at]);
    }
    printf("============================================================\n");
}
int main(void)
{
    int start, end, i, other;

    printf("\n============================================================\n");
    printf("             UPES BIDHOLI  /  CAMPUS NAVIGATOR\n");
    printf("============================================================\n");
    printf(" Choose your start and destination. Enter 0 to exit.\n");
    printf(" Main roads first. Use marked connectors where useful.\n\n");

    for (i = 0; i < (COUNT + 1) / 2; i++) {
        other = i + (COUNT + 1) / 2;
        printf(" %2d. %-29s", i + 1, name[i]);
        if (other < COUNT) printf(" %2d. %s", other + 1, name[other]);
        printf("\n");
    }
    while ((start = get_place("\nStart: ")) >= 0) {
        end = get_place("Destination: ");
        if (end < 0) break;
        show_route(start, end);
    }
    printf("\n Safe travels.\n");
    return 0;
}





















