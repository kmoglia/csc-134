// CSC 134
// M6BONUS1 - Text Adventure (Using Data Structures)
// Katherine Moglia
// 12/6/2026
//
// Based on the starter program m6lab2_0001.cpp from class.
// AI used: Claude (Anthropic). Prompt: "get the starter text adventure
// working, change the rooms and descriptions to an old police station
// cold case theme, and add a simple way to pick up objects."
// Claude helped with room names, descriptions, and the item/inventory code.

#include <iostream>
#include <string>
using namespace std;

// Define constants for directions
enum Direction {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3,
    NUM_DIRECTIONS = 4
};

// Direction strings for output
const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
    "north", "east", "south", "west"
};

// Define constants for rooms
enum Room {
    LOBBY = 0,
    SQUAD_ROOM = 1,
    INTERVIEW_ROOM = 2,
    EVIDENCE_ROOM = 3,
    RECORDS_BASEMENT = 4,
    BREAK_ROOM = 5,
    NUM_ROOMS = 6
};

int main() {
    // Room names array
    string roomNames[NUM_ROOMS] = {
        "Lobby",
        "Squad Room",
        "Interview Room",
        "Evidence Room",
        "Records Basement",
        "Break Room"
    };

    // Room descriptions array
    string roomDescriptions[NUM_ROOMS] = {
        "The front lobby of the old precinct. The front desk is empty and the phone has been off the hook for years.",
        "Rows of metal desks covered in dust. A whiteboard on the wall still has half a timeline written on it.",
        "A small room with a steel table, two chairs, and a mirror that's definitely not just a mirror.",
        "Shelves of brown paper bags and boxes, all tagged and sealed. Most of the tags are faded.",
        "Filing cabinets as far as you can see. Somewhere down here is the case file nobody ever closed.",
        "A coffee maker that hasn't been cleaned since the 90s and a fridge you don't want to open."
    };

    // Parallel arrays for items - one item per room ("" means no item)
    string roomItems[NUM_ROOMS] = {
        "",             // Lobby
        "badge",        // Squad Room
        "notebook",     // Interview Room
        "key",          // Evidence Room
        "casefile",     // Records Basement
        "flashlight"    // Break Room
    };

    string itemDescriptions[NUM_ROOMS] = {
        "",
        "An old detective badge sitting in a desk drawer.",
        "A notebook with interview notes scribbled in the margins.",
        "A small brass key on a tag that says RECORDS.",
        "The cold case file. The last page is missing.",
        "A heavy flashlight. Batteries still work, somehow."
    };

    // Player inventory (regular array, not a vector)
    const int MAX_INVENTORY = NUM_ROOMS;
    string inventory[MAX_INVENTORY];
    int inventoryCount = 0;

    // Adjacency list using a 2D array
    // connections[from_room][direction] = to_room or -1 if no connection
    int connections[NUM_ROOMS][NUM_DIRECTIONS];

    // Initialize all connections to -1 (no connection)
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_DIRECTIONS; j++) {
            connections[i][j] = -1;
        }
    }

    // Define the connections between rooms using the Room enum
    // Lobby connections
    connections[LOBBY][NORTH] = SQUAD_ROOM;         // Lobby -> North -> Squad Room
    connections[LOBBY][EAST] = EVIDENCE_ROOM;       // Lobby -> East -> Evidence Room
    connections[LOBBY][WEST] = BREAK_ROOM;          // Lobby -> West -> Break Room

    // Squad Room connections
    connections[SQUAD_ROOM][SOUTH] = LOBBY;         // Squad Room -> South -> Lobby
    connections[SQUAD_ROOM][EAST] = INTERVIEW_ROOM; // Squad Room -> East -> Interview Room

    // Interview Room connections
    connections[INTERVIEW_ROOM][WEST] = SQUAD_ROOM; // Interview Room -> West -> Squad Room

    // Evidence Room connections
    connections[EVIDENCE_ROOM][WEST] = LOBBY;              // Evidence Room -> West -> Lobby
    connections[EVIDENCE_ROOM][SOUTH] = RECORDS_BASEMENT;  // Evidence Room -> South -> Records Basement

    // Records Basement connections
    connections[RECORDS_BASEMENT][NORTH] = EVIDENCE_ROOM;  // Records Basement -> North -> Evidence Room

    // Break Room connections
    connections[BREAK_ROOM][EAST] = LOBBY;          // Break Room -> East -> Lobby

    // Game state
    int currentRoom = LOBBY; // Start in the Lobby
    bool gameRunning = true;

    cout << "=== COLD CASE ===" << endl;
    cout << "You've been sent to the old precinct to find a case file nobody ever closed." << endl;
    cout << "Commands: north/south/east/west (n/s/e/w), look, take, inventory (i), help, quit (q)" << endl;

    // Game loop
    while (gameRunning) {
        // Display current room information
        cout << "\nYou are in the " << roomNames[currentRoom] << endl;
        cout << roomDescriptions[currentRoom] << endl;

        // Show item if there is one here
        if (roomItems[currentRoom] != "") {
            cout << "You see a " << roomItems[currentRoom] << " here." << endl;
        }

        // Show available exits
        cout << "Exits: ";
        bool hasExits = false;
        for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
            if (connections[currentRoom][dir] != -1) {
                cout << DIRECTION_NAMES[dir] << " ";
                hasExits = true;
            }
        }
        if (!hasExits) {
            cout << "none";
        }
        cout << endl;

        // Get player input
        string command;
        cout << "\nWhat would you like to do? ";
        cin >> command;

        // Figure out which direction was typed (-1 if not a direction)
        int moveDir = -1;
        if (command == "north" || command == "n") {
            moveDir = NORTH;
        } else if (command == "east" || command == "e") {
            moveDir = EAST;
        } else if (command == "south" || command == "s") {
            moveDir = SOUTH;
        } else if (command == "west" || command == "w") {
            moveDir = WEST;
        }

        // Process commands
        if (moveDir != -1) {
            int nextRoom = connections[currentRoom][moveDir];
            if (nextRoom == -1) {
                cout << "You can't go that way." << endl;
            }
            // The basement door is locked until you have the key
            else if (nextRoom == RECORDS_BASEMENT) {
                bool hasKey = false;
                for (int i = 0; i < inventoryCount; i++) {
                    if (inventory[i] == "key") {
                        hasKey = true;
                    }
                }
                if (hasKey) {
                    cout << "You unlock the basement door with the brass key." << endl;
                    currentRoom = nextRoom;
                } else {
                    cout << "The basement door is locked. There's a sign that says RECORDS." << endl;
                }
            } else {
                currentRoom = nextRoom;
            }
        } else if (command == "look") {
            if (roomItems[currentRoom] != "") {
                cout << itemDescriptions[currentRoom] << endl;
            } else {
                cout << "Nothing useful in here." << endl;
            }
        } else if (command == "take") {
            if (roomItems[currentRoom] != "") {
                inventory[inventoryCount] = roomItems[currentRoom];
                inventoryCount++;
                cout << "You took the " << roomItems[currentRoom] << "." << endl;

                // Win condition - found the case file
                if (roomItems[currentRoom] == "casefile") {
                    cout << "\nYou found the cold case file. Time to get it back upstairs and reopen it." << endl;
                    cout << "CASE REOPENED - you win!" << endl;
                    gameRunning = false;
                }

                roomItems[currentRoom] = ""; // item is gone from the room
            } else {
                cout << "There's nothing here to take." << endl;
            }
        } else if (command == "inventory" || command == "i") {
            if (inventoryCount == 0) {
                cout << "You aren't carrying anything." << endl;
            } else {
                cout << "You are carrying: ";
                for (int i = 0; i < inventoryCount; i++) {
                    cout << inventory[i] << " ";
                }
                cout << endl;
            }
        } else if (command == "help") {
            cout << "Commands: north/south/east/west (n/s/e/w), look, take, inventory (i), help, quit (q)" << endl;
        } else if (command == "quit" || command == "q") {
            gameRunning = false;
        } else {
            cout << "I don't understand that command." << endl;
        }
    }

    cout << "Thanks for playing!" << endl;
    return 0;
}
